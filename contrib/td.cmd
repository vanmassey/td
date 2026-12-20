@echo off
setlocal EnableExtensions EnableDelayedExpansion
set "DB=%USERPROFILE%\.td_todos"
if not exist "%DB%" type nul >"%DB%"

set "CMD=%~1"
if "%CMD%"=="" set "CMD=open"

if /i "%CMD%"=="-h" goto usage
if /i "%CMD%"=="--help" goto usage
if /i "%CMD%"=="-V" goto version
if /i "%CMD%"=="--version" goto version
if /i "%CMD%"=="add" goto add
if /i "%CMD%"=="ls" goto lsall
if /i "%CMD%"=="list" goto lsall
if /i "%CMD%"=="done" goto markdone
if /i "%CMD%"=="undo" goto markundo
if /i "%CMD%"=="rm" goto rm
if /i "%CMD%"=="clear" goto clear
if /i "%CMD%"=="open" goto lsopen
goto usage

:version
echo td 1.0
echo Copyright (C) 2026 mvanm
echo License GPLv3+: GNU GPL version 3 or later ^<https://gnu.org/licenses/gpl.html^>.
echo This is free software: you are free to change and redistribute it.
echo There is NO WARRANTY, to the extent permitted by law.
exit /b 0

:usage
echo td — tiny todo
echo   td              list open items
echo   td ls           list all items
echo   td add ^<text^>   add an item
echo   td done ^<n^>     mark item n done
echo   td undo ^<n^>     mark item n open
echo   td rm ^<n^>       delete item n
echo   td clear        delete completed items
exit /b 1

:add
if "%~2"=="" goto usage
set "TEXT="
:addloop
if "%~2"=="" goto addwrite
if defined TEXT (set "TEXT=!TEXT! %~2") else (set "TEXT=%~2")
shift
goto addloop
:addwrite
>>"%DB%" echo 0^|%TEXT%
echo added: %TEXT%
exit /b 0

:lsopen
set "N=0"
set "SHOWN=0"
for /f "usebackq delims=" %%L in ("%DB%") do (
  set /a N+=1
  set "LINE=%%L"
  set "DONE=!LINE:~0,1!"
  set "TEXT=!LINE:~2!"
  if not "!DONE!"=="1" (
    set /a SHOWN+=1
    echo   !N!  [ ]  !TEXT!
  )
)
if !SHOWN! equ 0 echo (no open items)
exit /b 0

:lsall
set "N=0"
set "SHOWN=0"
for /f "usebackq delims=" %%L in ("%DB%") do (
  set /a N+=1
  set /a SHOWN+=1
  set "LINE=%%L"
  set "DONE=!LINE:~0,1!"
  set "TEXT=!LINE:~2!"
  if "!DONE!"=="1" (echo   !N!  [x]  !TEXT!) else (echo   !N!  [ ]  !TEXT!)
)
if !SHOWN! equ 0 echo (empty)
exit /b 0

:markdone
call :rewrite 1 "%~2"
exit /b %ERRORLEVEL%

:markundo
call :rewrite 0 "%~2"
exit /b %ERRORLEVEL%

:rm
call :rewrite rm "%~2"
exit /b %ERRORLEVEL%

:rewrite
set "ACTION=%~1"
set "TARGET=%~2"
if "%TARGET%"=="" (
  echo td: need a valid item number
  exit /b 1
)
set "I=0"
set "HIT=0"
>"%DB%.tmp" (
  for /f "usebackq delims=" %%L in ("%DB%") do (
    set /a I+=1
    set "LINE=%%L"
    if !I! equ %TARGET% (
      set "HIT=1"
      if not "%ACTION%"=="rm" echo %ACTION%^|!LINE:~2!
    ) else (
      echo %%L
    )
  )
)
if !HIT! equ 0 (
  del "%DB%.tmp" >nul 2>&1
  echo td: need a valid item number
  exit /b 1
)
move /y "%DB%.tmp" "%DB%" >nul
exit /b 0

:clear
>"%DB%.tmp" (
  for /f "usebackq delims=" %%L in ("%DB%") do (
    set "LINE=%%L"
    if not "!LINE:~0,1!"=="1" echo %%L
  )
)
move /y "%DB%.tmp" "%DB%" >nul
exit /b 0
