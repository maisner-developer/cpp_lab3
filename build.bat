@echo off
echo =======================================
echo    Building Banking System
echo =======================================

REM Try Visual Studio 2022 BuildTools first
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" (
    call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64
    goto :build
)

REM Try Visual Studio 2022 Community
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" (
    call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
    goto :build
)

REM Try Visual Studio 2022 Enterprise
if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat" (
    call "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat" x64
    goto :build
)

echo Error: Visual Studio 2022 not found
exit /b 1

:build
if not exist bin mkdir bin

echo.
echo Compiling...
set compilerflags=/Od /Zi /EHsc /std:c++17 /I include /utf-8
set linkerflags=/OUT:bin\banking.exe
cl.exe %compilerflags% src\*.cpp /link %linkerflags%

if %ERRORLEVEL% == 0 (
    del bin\*.ilk *.obj *.pdb 2>nul
    echo.
    echo =======================================
    echo    Build successful!
    echo    Executable: bin\banking.exe
    echo =======================================
) else (
    echo.
    echo =======================================
    echo    Build failed!
    echo =======================================
)

exit /b %ERRORLEVEL%