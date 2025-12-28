@echo off
set CUR_FILE_PATH=%~dp0
set MSYS2_SHELL="%CUR_FILE_PATH%..\..\msys2_shell.cmd"
set CHERE_INVOKING=enabled_from_arguments
call %MSYS2_SHELL% -defterm -no-start -mingw32 /usr/bin/gitk &
