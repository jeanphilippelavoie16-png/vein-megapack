/* mp_net.c - MegaManager network + file helper, compiled into mp_native.dll (entry "mm_net_kick", loaded from Lua with
   package.loadlib). No Lua API is used: Lua writes job files, calls mm_net_kick(), then polls status files.

   Jobs: <dll dir>\jobs\<name>.job, UTF-8 "key=value" lines. mm_net_kick() renames every *.job to *.run and starts one
   worker thread per job. Each worker writes <name>.status (atomically: .tmp + MoveFileEx) with:
       state=running|done|error   got=<bytes>   total=<bytes or -1>   sha256=<hex>   error=<text>
   Kinds:
     kind=get     url=https://...  out=<abs path>  max=<bytes, <= 512 MiB>  sha256=<expected hex, optional>
                  HTTPS only (test mode: http://127.0.0.1 while allow_localhost.txt exists). Every hop (redirects are followed by hand, max 6) must be on the host allowlist below.
                  Body goes to <out>.part; on success (size <= max, sha256 matches when given) it is renamed to <out>.
     kind=unzip   zip=<abs path>  dest=<abs dir>
                  Lists the zip with Windows' own tar.exe first and refuses absolute paths, drive letters and ".."
                  entries, then extracts with tar.exe (no console window). The entry list goes to <name>.list.
     kind=spawn   cmd=<abs path to a .cmd inside the MegaManager data folder>
                  Starts it detached with no window (used for the apply-on-exit helper). Nothing else can be started.
   Nothing downloaded is ever executed: "get" writes bytes, "unzip" extracts, "spawn" only runs our own .cmd file. */
#include <windows.h>
#include <winhttp.h>
#include <bcrypt.h>
#include <stdio.h>
#include <string.h>

#define MAX_BODY (512ull * 1024 * 1024)
static const wchar_t *ALLOWED_HOSTS[] = { L"github.com", L"objects.githubusercontent.com", L"release-assets.githubusercontent.com",
                                          L"raw.githubusercontent.com", L"codeload.github.com", NULL };

static char g_ndir[MAX_PATH];  /* dll dir with trailing backslash */

typedef struct { char name[MAX_PATH]; char kind[16]; char url[2048]; char out[MAX_PATH]; char zip[MAX_PATH]; char dest[MAX_PATH];
                 char cmd[MAX_PATH]; char sha[80]; unsigned long long max; } Job;

static void nowdir(void) {
    HMODULE self = NULL;
    if (g_ndir[0]) return;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)&nowdir, &self);
    GetModuleFileNameA(self, g_ndir, MAX_PATH);
    { char *s = strrchr(g_ndir, '\\'); if (s) s[1] = 0; }
}

static void status(const Job *j, const char *state, unsigned long long got, long long total, const char *sha, const char *err) {
    char p[MAX_PATH], t[MAX_PATH]; FILE *f;
    _snprintf_s(p, sizeof p, _TRUNCATE, "%sjobs\\%s.status", g_ndir, j->name);
    _snprintf_s(t, sizeof t, _TRUNCATE, "%s.tmp", p);
    if (fopen_s(&f, t, "wb") != 0 || !f) return;
    fprintf(f, "state=%s\ngot=%llu\ntotal=%lld\nsha256=%s\nerror=%s\n", state, got, total, sha ? sha : "", err ? err : "");
    fclose(f);
    /* the reader (Lua poll) may have the old .status open for a moment: retry, or the final state is lost */
    { int i; for (i = 0; i < 100 && !MoveFileExA(t, p, MOVEFILE_REPLACE_EXISTING); i++) Sleep(10); }
}

static void hex(const unsigned char *b, int n, char *out) {
    static const char *H = "0123456789abcdef"; int i;
    for (i = 0; i < n; i++) { out[i * 2] = H[b[i] >> 4]; out[i * 2 + 1] = H[b[i] & 15]; }
    out[n * 2] = 0;
}

static int hostAllowed(const wchar_t *h) {
    int i;
    for (i = 0; ALLOWED_HOSTS[i]; i++) if (!_wcsicmp(h, ALLOWED_HOSTS[i])) return 1;
    return 0;
}

/* Test mode for a local feed: plain http to 127.0.0.1 only, and only while <dll dir>\allow_localhost.txt exists.
   That file is never shipped (release script and Lua never create it); without it every hop must be HTTPS + allowlisted. */
static int localTestOn(void) {
    char p[MAX_PATH];
    _snprintf_s(p, sizeof p, _TRUNCATE, "%sallow_localhost.txt", g_ndir);
    return GetFileAttributesA(p) != INVALID_FILE_ATTRIBUTES;
}

static int absPath(const char *p) { return p[0] && p[1] == ':' && (p[2] == '\\' || p[2] == '/'); }

/* create every missing folder above a file path (no console window, unlike "mkdir" from Lua) */
static void mkparents(const char *file) {
    char b[MAX_PATH]; char *q;
    strcpy_s(b, sizeof b, file);
    for (q = b + 3; *q; q++) if (*q == '\\' || *q == '/') { char c = *q; *q = 0; CreateDirectoryA(b, NULL); *q = c; }
}

/* ---------------------------------------------------------------- GET */
static void doGet(Job *j) {
    wchar_t url[2048], host[256], path[2048], loc[2048];
    HINTERNET ses = NULL, con = NULL, req = NULL;
    BCRYPT_ALG_HANDLE alg = NULL; BCRYPT_HASH_HANDLE hh = NULL;
    unsigned char digest[32], buf[65536]; char shahex[65], part[MAX_PATH + 8], err[400] = "";
    unsigned long long got = 0; long long total = -1; int hop, ok = 0, secure = 1, local = 0; INTERNET_PORT port = INTERNET_DEFAULT_HTTPS_PORT; FILE *f = NULL;
    MultiByteToWideChar(CP_UTF8, 0, j->url, -1, url, 2048);
    if (j->max == 0 || j->max > MAX_BODY) j->max = MAX_BODY;
    if (!absPath(j->out)) { status(j, "error", 0, -1, "", "out path must be absolute"); return; }
    _snprintf_s(part, sizeof part, _TRUNCATE, "%s.part", j->out);
    mkparents(j->out);
    ses = WinHttpOpen(L"MegaManager/1.0 (VEIN mod manager)", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!ses) { status(j, "error", 0, -1, "", "WinHttpOpen failed"); return; }
    WinHttpSetTimeouts(ses, 10000, 10000, 15000, 30000);
    for (hop = 0; hop < 7; hop++) {
        URL_COMPONENTS uc; DWORD code = 0, sz = sizeof code; DWORD flags = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
        memset(&uc, 0, sizeof uc); uc.dwStructSize = sizeof uc;
        uc.lpszHostName = host; uc.dwHostNameLength = 256; uc.lpszUrlPath = path; uc.dwUrlPathLength = 2048;
        { wchar_t extra[1024]; uc.lpszExtraInfo = extra; uc.dwExtraInfoLength = 1024;
          if (!WinHttpCrackUrl(url, 0, 0, &uc)) { strcpy_s(err, sizeof err, "bad url"); goto done; }
          secure = uc.nScheme == INTERNET_SCHEME_HTTPS;
          local = uc.nScheme == INTERNET_SCHEME_HTTP && !_wcsicmp(host, L"127.0.0.1") && localTestOn();
          port = local ? uc.nPort : INTERNET_DEFAULT_HTTPS_PORT;
          if (!secure && !local) { strcpy_s(err, sizeof err, "refused: not https"); goto done; }
          if (secure && !hostAllowed(host)) { char h8[256]; WideCharToMultiByte(CP_UTF8, 0, host, -1, h8, 256, NULL, NULL);
              _snprintf_s(err, sizeof err, _TRUNCATE, "refused: host %s is not on the allowlist", h8); goto done; }
          wcscat_s(path, 2048, extra); }
        if (req) { WinHttpCloseHandle(req); req = NULL; } if (con) { WinHttpCloseHandle(con); con = NULL; }
        con = WinHttpConnect(ses, host, port, 0);
        if (!con) { strcpy_s(err, sizeof err, "connect failed"); goto done; }
        req = WinHttpOpenRequest(con, L"GET", path, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, secure ? WINHTTP_FLAG_SECURE : 0);
        if (!req) { strcpy_s(err, sizeof err, "request failed"); goto done; }
        WinHttpSetOption(req, WINHTTP_OPTION_REDIRECT_POLICY, &flags, sizeof flags);
        if (!WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) || !WinHttpReceiveResponse(req, NULL)) {
            _snprintf_s(err, sizeof err, _TRUNCATE, "no answer (winhttp error %lu)", GetLastError()); goto done; }
        WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &code, &sz, WINHTTP_NO_HEADER_INDEX);
        if (code == 301 || code == 302 || code == 303 || code == 307 || code == 308) {
            DWORD ls = sizeof loc;
            if (!WinHttpQueryHeaders(req, WINHTTP_QUERY_LOCATION, WINHTTP_HEADER_NAME_BY_INDEX, loc, &ls, WINHTTP_NO_HEADER_INDEX)) {
                strcpy_s(err, sizeof err, "redirect without location"); goto done; }
            wcscpy_s(url, 2048, loc);
            continue;
        }
        if (code != 200) { _snprintf_s(err, sizeof err, _TRUNCATE, "HTTP %lu", code); goto done; }
        { wchar_t cl[32]; DWORD cls = sizeof cl;
          if (WinHttpQueryHeaders(req, WINHTTP_QUERY_CONTENT_LENGTH, WINHTTP_HEADER_NAME_BY_INDEX, cl, &cls, WINHTTP_NO_HEADER_INDEX)) total = _wtoi64(cl); }
        if (total > (long long)j->max) { _snprintf_s(err, sizeof err, _TRUNCATE, "refused: file is %lld bytes, limit %llu", total, j->max); goto done; }
        ok = 1; break;
    }
    if (!ok) { if (!err[0]) strcpy_s(err, sizeof err, "too many redirects"); goto done; }
    ok = 0;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, NULL, 0) != 0 || BCryptCreateHash(alg, &hh, NULL, 0, NULL, 0, 0) != 0) {
        strcpy_s(err, sizeof err, "sha256 unavailable"); goto done; }
    if (fopen_s(&f, part, "wb") != 0 || !f) { _snprintf_s(err, sizeof err, _TRUNCATE, "cannot write %s", part); goto done; }
    status(j, "running", 0, total, "", "");
    for (;;) {
        DWORD n = 0, tick = GetTickCount();
        if (!WinHttpReadData(req, buf, sizeof buf, &n)) { strcpy_s(err, sizeof err, "connection lost"); goto done; }
        if (n == 0) break;
        got += n;
        if (got > j->max) { _snprintf_s(err, sizeof err, _TRUNCATE, "refused: more than %llu bytes", j->max); goto done; }
        fwrite(buf, 1, n, f);
        BCryptHashData(hh, buf, n, 0);
        if ((got & 0x3FFFF) < n) status(j, "running", got, total, "", "");
        (void)tick;
    }
    fclose(f); f = NULL;
    BCryptFinishHash(hh, digest, 32, 0); hex(digest, 32, shahex);
    if (total >= 0 && (unsigned long long)total != got) { strcpy_s(err, sizeof err, "download incomplete"); goto done; }
    if (j->sha[0] && _stricmp(j->sha, shahex) != 0) {
        _snprintf_s(err, sizeof err, _TRUNCATE, "sha256 mismatch: expected %s got %s", j->sha, shahex); goto done; }
    if (!MoveFileExA(part, j->out, MOVEFILE_REPLACE_EXISTING)) { strcpy_s(err, sizeof err, "cannot rename .part"); goto done; }
    ok = 1;
    status(j, "done", got, total, shahex, "");
done:
    if (f) fclose(f);
    if (!ok) { DeleteFileA(part); status(j, "error", got, total, "", err); }
    if (hh) BCryptDestroyHash(hh); if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    if (req) WinHttpCloseHandle(req); if (con) WinHttpCloseHandle(con); if (ses) WinHttpCloseHandle(ses);
}

/* ---------------------------------------------------------------- tar.exe (no window) */
static DWORD runHidden2(const char *, const char *, DWORD);
static SRWLOCK g_spawnLock = SRWLOCK_INIT; /* one child at a time: no other job's inheritable handle leaks into it */
static DWORD runHidden(const char *cmdline, const char *stdoutFile, DWORD waitMs) {
    DWORD r;
    AcquireSRWLockExclusive(&g_spawnLock); r = runHidden2(cmdline, stdoutFile, waitMs); ReleaseSRWLockExclusive(&g_spawnLock);
    return r;
}
static DWORD runHidden2(const char *cmdline, const char *stdoutFile, DWORD waitMs) {
    STARTUPINFOA si; PROCESS_INFORMATION pi; SECURITY_ATTRIBUTES sa = { sizeof sa, NULL, TRUE }; HANDLE h = INVALID_HANDLE_VALUE;
    DWORD code = (DWORD)-1; char cl[4096];
    memset(&si, 0, sizeof si); si.cb = sizeof si;
    if (stdoutFile) {
        h = CreateFileA(stdoutFile, GENERIC_WRITE, FILE_SHARE_READ, &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (h == INVALID_HANDLE_VALUE) return (DWORD)-2;
        si.dwFlags = STARTF_USESTDHANDLES; si.hStdOutput = h; si.hStdError = h; si.hStdInput = NULL;
    }
    strcpy_s(cl, sizeof cl, cmdline);
    if (!CreateProcessA(NULL, cl, NULL, NULL, stdoutFile ? TRUE : FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        if (h != INVALID_HANDLE_VALUE) CloseHandle(h); return (DWORD)-3; }
    if (WaitForSingleObject(pi.hProcess, waitMs) == WAIT_OBJECT_0) GetExitCodeProcess(pi.hProcess, &code);
    else TerminateProcess(pi.hProcess, 1);
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    return code;
}

static void doUnzip(Job *j) {
    char tar[MAX_PATH], cl[4096], list[MAX_PATH], line[1024], err[400] = ""; FILE *f; int n = 0, bad = 0; DWORD rc;
    if (!absPath(j->zip) || !absPath(j->dest) || strchr(j->zip, '"') || strchr(j->dest, '"')) { status(j, "error", 0, -1, "", "bad paths"); return; }
    GetSystemDirectoryA(tar, MAX_PATH); strcat_s(tar, MAX_PATH, "\\tar.exe");
    if (GetFileAttributesA(tar) == INVALID_FILE_ATTRIBUTES) { status(j, "error", 0, -1, "", "tar.exe not found (Windows 10 1803+ needed)"); return; }
    _snprintf_s(list, sizeof list, _TRUNCATE, "%sjobs\\%s.list", g_ndir, j->name);
    _snprintf_s(cl, sizeof cl, _TRUNCATE, "\"%s\" -tf \"%s\"", tar, j->zip);
    status(j, "running", 0, -1, "", "");
    rc = runHidden(cl, list, 60000);
    if (rc != 0) { _snprintf_s(err, sizeof err, _TRUNCATE, "zip unreadable (tar %ld)", (long)rc); status(j, "error", 0, -1, "", err); return; }
    if (fopen_s(&f, list, "rb") != 0 || !f) { status(j, "error", 0, -1, "", "no list"); return; }
    while (fgets(line, sizeof line, f)) {
        size_t L = strlen(line); while (L && (line[L-1] == '\n' || line[L-1] == '\r')) line[--L] = 0;
        if (!L) continue;
        n++;
        if (line[0] == '/' || line[0] == '\\' || strchr(line, ':') || strstr(line, "..")) { bad = 1; _snprintf_s(err, sizeof err, _TRUNCATE, "refused entry: %s", line); }
    }
    fclose(f);
    if (bad) { status(j, "error", 0, -1, "", err); return; }
    if (n == 0) { status(j, "error", 0, -1, "", "zip is empty"); return; }
    { char d[MAX_PATH]; _snprintf_s(d, sizeof d, _TRUNCATE, "%s\\x", j->dest); mkparents(d); }
    _snprintf_s(cl, sizeof cl, _TRUNCATE, "\"%s\" -xf \"%s\" -C \"%s\"", tar, j->zip, j->dest);
    rc = runHidden(cl, NULL, 300000);
    if (rc != 0) { _snprintf_s(err, sizeof err, _TRUNCATE, "extract failed (tar %ld)", (long)rc); status(j, "error", 0, -1, "", err); return; }
    status(j, "done", (unsigned long long)n, n, "", "");
}

static void doSpawn(Job *j) {
    char data[MAX_PATH], full[MAX_PATH], cl[MAX_PATH * 2], *slash; size_t L; STARTUPINFOA si; PROCESS_INFORMATION pi;
    /* only <Mods>\MegaManager\data\*.cmd : dll lives in <Mods>\MegaManager\native\ */
    strcpy_s(data, sizeof data, g_ndir); L = strlen(data); if (L) data[L - 1] = 0;
    slash = strrchr(data, '\\'); if (!slash) { status(j, "error", 0, -1, "", "bad dll dir"); return; }
    strcpy_s(slash + 1, sizeof data - (slash + 1 - data), "data\\");
    if (!GetFullPathNameA(j->cmd, MAX_PATH, full, NULL) || _strnicmp(full, data, strlen(data)) != 0 || strchr(full + strlen(data), '\\')
        || strlen(full) < 5 || _stricmp(full + strlen(full) - 4, ".cmd") != 0 || strchr(full, '"')) {
        status(j, "error", 0, -1, "", "refused: only MegaManager\\data\\*.cmd can be started"); return; }
    memset(&si, 0, sizeof si); si.cb = sizeof si;
    _snprintf_s(cl, sizeof cl, _TRUNCATE, "cmd.exe /d /c \"%s\"", full);
    /* must outlive the game: try to leave the game's job object first (Steam), else start normally */
    if (!CreateProcessA(NULL, cl, NULL, NULL, FALSE, CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP | CREATE_BREAKAWAY_FROM_JOB, NULL, data, &si, &pi)
        && !CreateProcessA(NULL, cl, NULL, NULL, FALSE, CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP, NULL, data, &si, &pi)) {
        status(j, "error", 0, -1, "", "could not start helper"); return; }
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    status(j, "done", 0, 0, "", "");
}

static DWORD WINAPI worker(LPVOID p) {
    Job *j = (Job *)p;
    __try {
        if (!strcmp(j->kind, "get")) doGet(j);
        else if (!strcmp(j->kind, "unzip")) doUnzip(j);
        else if (!strcmp(j->kind, "spawn")) doSpawn(j);
        else status(j, "error", 0, -1, "", "unknown kind");
    } __except (EXCEPTION_EXECUTE_HANDLER) { status(j, "error", 0, -1, "", "native exception"); }
    HeapFree(GetProcessHeap(), 0, j);
    return 0;
}

static void readJob(const char *path, Job *j) {
    char line[2400]; FILE *f;
    if (fopen_s(&f, path, "rb") != 0 || !f) return;
    while (fgets(line, sizeof line, f)) {
        char *eq = strchr(line, '='), *v; size_t L = strlen(line);
        while (L && (line[L-1] == '\n' || line[L-1] == '\r')) line[--L] = 0;
        if (!eq) continue; *eq = 0; v = eq + 1;
        if (!strcmp(line, "kind")) strcpy_s(j->kind, sizeof j->kind, v);
        else if (!strcmp(line, "url")) strcpy_s(j->url, sizeof j->url, v);
        else if (!strcmp(line, "out")) strcpy_s(j->out, sizeof j->out, v);
        else if (!strcmp(line, "zip")) strcpy_s(j->zip, sizeof j->zip, v);
        else if (!strcmp(line, "dest")) strcpy_s(j->dest, sizeof j->dest, v);
        else if (!strcmp(line, "cmd")) strcpy_s(j->cmd, sizeof j->cmd, v);
        else if (!strcmp(line, "sha256")) strcpy_s(j->sha, sizeof j->sha, v);
        else if (!strcmp(line, "max")) j->max = _strtoui64(v, NULL, 10);
    }
    fclose(f);
}

/* Lua: package.loadlib(dll, "mm_net_kick")() - starts every pending job; returns no values */
__declspec(dllexport) int mm_net_kick(void *L) {
    char pat[MAX_PATH], from[MAX_PATH], to[MAX_PATH]; WIN32_FIND_DATAA fd; HANDLE h;
    (void)L; nowdir();
    _snprintf_s(pat, sizeof pat, _TRUNCATE, "%sjobs", g_ndir); CreateDirectoryA(pat, NULL);
    { FILE *df; _snprintf_s(pat, sizeof pat, _TRUNCATE, "%sjobs\\_dir.txt", g_ndir);  /* absolute dll folder, for Lua */
      if (fopen_s(&df, pat, "wb") == 0 && df) { fputs(g_ndir, df); fclose(df); } }
    _snprintf_s(pat, sizeof pat, _TRUNCATE, "%sjobs\\*.job", g_ndir);
    h = FindFirstFileA(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    do {
        Job *j = (Job *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(Job)); char *dot; HANDLE t;
        if (!j) break;
        _snprintf_s(from, sizeof from, _TRUNCATE, "%sjobs\\%s", g_ndir, fd.cFileName);
        strcpy_s(j->name, sizeof j->name, fd.cFileName); dot = strrchr(j->name, '.'); if (dot) *dot = 0;
        _snprintf_s(to, sizeof to, _TRUNCATE, "%sjobs\\%s.run", g_ndir, j->name);
        if (!MoveFileExA(from, to, MOVEFILE_REPLACE_EXISTING)) { HeapFree(GetProcessHeap(), 0, j); continue; }
        readJob(to, j);
        status(j, "queued", 0, -1, "", "");
        t = CreateThread(NULL, 0, worker, j, 0, NULL);
        if (t) CloseHandle(t); else { status(j, "error", 0, -1, "", "no thread"); HeapFree(GetProcessHeap(), 0, j); }
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    return 0;
}
