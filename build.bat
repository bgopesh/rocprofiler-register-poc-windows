@echo off
REM Build script for ROCProfiler-Register Windows POC

echo ======================================
echo ROCProfiler-Register Windows POC Build
echo ======================================
echo.

REM Get the directory where this script is located
set SCRIPT_DIR=%~dp0
cd /d "%SCRIPT_DIR%"

REM Create build directory
if not exist build mkdir build
cd build

echo [1/3] Configuring CMake...
cmake -G "Visual Studio 17 2022" -A x64 ^
      -DCMAKE_PREFIX_PATH=C:/opt/rocm ^
      ..

if %ERRORLEVEL% neq 0 (
    echo ERROR: CMake configuration failed!
    exit /b 1
)

echo.
echo [2/3] Building Release configuration...
cmake --build . --config Release

if %ERRORLEVEL% neq 0 (
    echo ERROR: Build failed!
    exit /b 1
)

echo.
echo [3/3] Build complete!
echo.
echo Executables and DLLs are in: %SCRIPT_DIR%build\Release
echo.
echo To run the POC:
echo   cd Release
echo   test-rocprofiler-register-poc.exe
echo.

exit /b 0
