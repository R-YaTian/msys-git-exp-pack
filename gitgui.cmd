@echo off
set CUR_FILE_PATH=%~dp0
set MSYS2_ROOT=%CUR_FILE_PATH%..\..
set MSYS2_SHELL="%MSYS2_ROOT%\msys2_shell.cmd"

:: Search for wish.exe in MSYS2 toolchain priority order.
set MSYS2_ENV=
for %%P in (
	"mingw64"
	"mingw32"
	"ucrt64"
	"clang64"
) do call :find_tk "%%~P"

if not defined MSYS2_ENV (
	echo No installed Tk package was found in mingw32, mingw64, clang64, or ucrt64.
	echo Install the appropriate Tk package before running Git GUI.
	exit /b 1
)

set CHERE_INVOKING=enabled_from_arguments
call %MSYS2_SHELL% -defterm -no-start %MSYS2_ENV% /usr/bin/gitgui &
exit /b %errorlevel%

:find_tk
if defined MSYS2_ENV exit /b 0
if exist "%MSYS2_ROOT%\%~1\bin\wish.exe" set MSYS2_ENV=-%~1
exit /b 0
