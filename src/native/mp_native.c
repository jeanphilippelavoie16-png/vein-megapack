/* mp_native.c - MegaPack native helper (loaded from Lua with package.loadlib, entry "mp_rescan").
   UE4SS Lua mods start after UVeinAssetManager has scanned the asset index, so the entries our pak index adds
   (LoadPakAssetRegistryFile) never reach the manager's lists, and the game's own UI crashes on our items
   (FVirtualItemInstance::GetItemClass -> GetDataAssetClassByName returns null -> UInventoryWindowWidget::SortItems).
   This calls the game's own UVeinAssetManager::RescanAssets() and OnCacheDataAssetsChanged() once, on the game thread.
   Addresses (RVAs) come from the PDB that ships with the game, in mp_native.cfg next to this DLL. The helper refuses
   to run if the exe's PE timestamp / image size differ from the cfg, or if the first bytes of a function differ.
   Result: one line in mp_native.log next to the DLL. No Lua API is used (the function returns 0 values). */
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef void *(*GetFn)(void);
typedef int (*RescanFn)(void *self);
typedef void (*CacheFn)(void *self, void *cvar);

static char g_dir[MAX_PATH];
static int g_done = 0;

static void out(const char *msg) {
    char p[MAX_PATH]; FILE *f;
    _snprintf_s(p, sizeof p, _TRUNCATE, "%smp_native.log", g_dir);
    if (fopen_s(&f, p, "w") == 0 && f) { fputs(msg, f); fputs("\n", f); fclose(f); }
}

static int hexbytes(const char *s, unsigned char *b, int max) {
    int n = 0; unsigned v;
    while (*s && n < max) { while (*s == ' ') s++; if (!*s || *s == '\r' || *s == '\n') break;
        if (sscanf_s(s, "%2x", &v) != 1) break; b[n++] = (unsigned char)v; s += 2; }
    return n;
}

typedef struct { const char *key; unsigned long long rva; unsigned char sig[32]; int nsig; } Fn;

__declspec(dllexport) int mp_rescan(void *L) {
    char line[512], msg[600], cfgp[MAX_PATH]; FILE *f; HMODULE self = NULL, exe = GetModuleHandleA(NULL);
    unsigned long ts = 0, img = 0; int i, r = -1;
    Fn fn[3] = { { "UVeinAssetManager::Get" }, { "UVeinAssetManager::RescanAssets" }, { "UVeinAssetManager::OnCacheDataAssetsChanged" } };
    (void)L;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)&mp_rescan, &self);
    GetModuleFileNameA(self, g_dir, MAX_PATH);
    { char *s = strrchr(g_dir, '\\'); if (s) s[1] = 0; }
    if (g_done) { out("already ran this session"); return 0; }
    _snprintf_s(cfgp, sizeof cfgp, _TRUNCATE, "%smp_native.cfg", g_dir);
    if (fopen_s(&f, cfgp, "r") != 0 || !f) { out("FAILED: mp_native.cfg missing"); return 0; }
    while (fgets(line, sizeof line, f)) {
        char *eq = strchr(line, '='); if (line[0] == '#' || !eq) continue;
        *eq = 0; { char *k = line, *v = eq + 1; size_t n = strlen(k); while (n && k[n-1] == ' ') k[--n] = 0; while (*v == ' ') v++;
        if (!strcmp(k, "timestamp")) ts = strtoul(v, NULL, 0);
        else if (!strcmp(k, "image_size")) img = strtoul(v, NULL, 0);
        else for (i = 0; i < 3; i++) {
            size_t kl = strlen(fn[i].key);
            if (!strcmp(k, fn[i].key)) fn[i].rva = _strtoui64(v, NULL, 0);
            else if (!strncmp(k, fn[i].key, kl) && !strcmp(k + kl, ".bytes")) fn[i].nsig = hexbytes(v, fn[i].sig, 32);
        } }
    }
    fclose(f);
    {
        IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)exe; IMAGE_NT_HEADERS64 *nt = (IMAGE_NT_HEADERS64 *)((char *)exe + dos->e_lfanew);
        if (nt->FileHeader.TimeDateStamp != ts || nt->OptionalHeader.SizeOfImage != img) {
            _snprintf_s(msg, sizeof msg, _TRUNCATE, "SKIPPED: game exe changed (timestamp 0x%lx size 0x%lx, cfg 0x%lx 0x%lx). Rebuild mp_native.cfg from the new PDB.",
                nt->FileHeader.TimeDateStamp, nt->OptionalHeader.SizeOfImage, ts, img);
            out(msg); return 0;
        }
    }
    for (i = 0; i < 3; i++) {
        if (!fn[i].rva || fn[i].nsig < 8 || memcmp((char *)exe + fn[i].rva, fn[i].sig, fn[i].nsig) != 0) {
            _snprintf_s(msg, sizeof msg, _TRUNCATE, "SKIPPED: %s not found or bytes differ", fn[i].key); out(msg); return 0;
        }
    }
    __try {
        void *am = ((GetFn)((char *)exe + fn[0].rva))();
        if (!am) { out("SKIPPED: VeinAssetManager not created yet"); return 0; }
        r = ((RescanFn)((char *)exe + fn[1].rva))(am);
        ((CacheFn)((char *)exe + fn[2].rva))(am, NULL);
        g_done = 1;
        _snprintf_s(msg, sizeof msg, _TRUNCATE, "OK: RescanAssets() = %d, data asset cache rebuilt", r);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        _snprintf_s(msg, sizeof msg, _TRUNCATE, "FAILED: exception 0x%lx during rescan", GetExceptionCode());
    }
    out(msg);
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID p) { (void)h; (void)r; (void)p; return TRUE; }
