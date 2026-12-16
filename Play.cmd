@echo off
setlocal
pushd "%~dp0" || exit /b 1
if not exist "build\Play" mkdir "build\Play" || goto failed
"%SystemRoot%\System32\tar.exe" -xf "AfterHours-Windows.zip" -C "build\Play" || goto failed
cd /d "build\Play" || goto failed
AfterHours.exe
if errorlevel 1 goto failed
popd
exit /b 0

:failed
echo Check the error above. You can also extract AfterHours-Windows.zip and open AfterHours.exe directly.
pause
popd
exit /b 1
