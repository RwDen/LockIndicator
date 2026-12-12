@echo off
setlocal
cd /d "%~dp0"
for /f "tokens=*" %%i in ('"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath') do set "VSROOT=%%i"
if not defined VSROOT exit /b 1
call "%VSROOT%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 -no_logo || exit /b 1
if not exist artifacts mkdir artifacts
set "SRC=main.cpp"
set "OUT=LockIndicator"
set "SUB=windows"
if "%1"=="test" (
 set "SRC=..\..\tests\regression.cpp"
 set "OUT=regression"
 set "SUB=console"
)
cd src\LockIndicator
rc.exe /nologo /fo ..\..\artifacts\app.res app.rc || exit /b 1
cl.exe /nologo /utf-8 /std:c++17 /W4 /EHsc /MT /O1 /GL /Gy /Gw /guard:cf /DUNICODE /D_UNICODE /DWINVER=0x0A00 /D_WIN32_WINNT=0x0A00 /Fo..\..\artifacts\ %SRC% ..\..\artifacts\app.res /link /OUT:..\..\artifacts\%OUT%.exe /SUBSYSTEM:%SUB% /LTCG /OPT:REF /OPT:ICF /INCREMENTAL:NO /DYNAMICBASE /HIGHENTROPYVA /NXCOMPAT /guard:cf /CETCOMPAT /MANIFEST:EMBED /MANIFESTINPUT:app.manifest user32.lib gdi32.lib gdiplus.lib shell32.lib winmm.lib runtimeobject.lib advapi32.lib ole32.lib uuid.lib || exit /b 1
dumpbin /dependents ..\..\artifacts\%OUT%.exe
for %%f in (..\..\artifacts\%OUT%.exe) do echo %%~nxf %%~zf bytes
