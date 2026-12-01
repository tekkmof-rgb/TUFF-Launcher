@echo off
setlocal
where cmake >nul 2>nul || (echo CMake not found & exit /b 1)
cmake -S . -B build
if errorlevel 1 exit /b 1
cmake --build build --config Release --parallel
if errorlevel 1 exit /b 1
echo Build completed. See build\Release\TUFF.exe
