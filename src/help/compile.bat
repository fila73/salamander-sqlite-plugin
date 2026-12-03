@echo off
rem Builds sqlite.chm for English and Czech into ..\..\build\<config>_x64\help\<language>\sqlite.chm
rem (the host loads help\<language>\sqlite.chm from its own directory; see SetHelpFileName in sqlite.cpp).
rem Usage: compile.bat [Release_x64]   (default Release_x64)
setlocal
set HHCEXE=%LOCALAPPDATA%\Programs\HTML Help Workshop\hhc.exe
if not exist "%HHCEXE%" set HHCEXE=C:\Program Files (x86)\HTML Help Workshop\hhc.exe
if not exist "%HHCEXE%" (
  echo Unable to find HTML Help Workshop ^(hhc.exe^).
  exit /b 2
)
set CFG=%1
if "%CFG%"=="" set CFG=Release_x64
set OUT=%~dp0..\..\build\%CFG%\help
set RC=0
for %%L in (english czech) do (
  pushd "%~dp0%%L"
  rem hhc.exe returns 1 on success and 0 on failure
  "%HHCEXE%" sqlite.hhp
  if errorlevel 2 set RC=1
  if not exist sqlite.chm set RC=1
  if exist sqlite.chm (
    if not exist "%OUT%\%%L" mkdir "%OUT%\%%L"
    move /y sqlite.chm "%OUT%\%%L\sqlite.chm" >nul
  )
  popd
)
if "%RC%"=="1" (echo Help build FAILED & exit /b 1)
echo Help built into %OUT%
endlocal
exit /b 0
