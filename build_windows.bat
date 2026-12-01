@echo off
setlocal
cd /d "%~dp0"
if "%QT_DIR%"=="" (
  echo Set QT_DIR to your Qt MSVC installation, for example:
  echo set QT_DIR=C:\Qt\6.8.3\msvc2022_64
  echo Then run this file again.
  pause
  exit /b 1
)
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="%QT_DIR%"
if errorlevel 1 goto failed
cmake --build build --config Release --parallel
if errorlevel 1 goto failed
if not exist "build\Release\TUFF.exe" goto failed
if not exist dist mkdir dist
copy /Y "build\Release\TUFF.exe" "dist\TUFF.exe" >nul
"%QT_DIR%\bin\windeployqt.exe" --release --compiler-runtime --qmldir qml "dist\TUFF.exe"
if errorlevel 1 goto failed
echo.
echo Build complete: dist\TUFF.exe
pause
exit /b 0
:failed
echo Build failed. Check the errors above.
pause
exit /b 1
