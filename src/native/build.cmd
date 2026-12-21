@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d %~dp0
cl /nologo /O2 /W3 /LD /MT mp_native.c mp_net.c /link /DLL /OUT:mp_native.dll kernel32.lib winhttp.lib bcrypt.lib
