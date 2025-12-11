@echo off
setlocal
set PATH=%PATH%;C:\Users\HP\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin

WHERE gcc >nul 2>nul
IF %ERRORLEVEL% EQU 0 (
    echo Found gcc, compiling...
    gcc main.c -o encrypt.exe
    IF %ERRORLEVEL% EQU 0 (
        echo Compilation successful: encrypt.exe
    ) ELSE (
        echo Compilation failed.
    )
    goto :EOF
)

WHERE cl >nul 2>nul
IF %ERRORLEVEL% EQU 0 (
    echo Found cl ^(MSVC^), compiling...
    cl main.c /Fe:encrypt.exe
    IF %ERRORLEVEL% EQU 0 (
        echo Compilation successful: encrypt.exe
    ) ELSE (
        echo Compilation failed.
    )
    goto :EOF
)

WHERE clang >nul 2>nul
IF %ERRORLEVEL% EQU 0 (
    echo Found clang, compiling...
    clang main.c -o encrypt.exe
    IF %ERRORLEVEL% EQU 0 (
        echo Compilation successful: encrypt.exe
    ) ELSE (
        echo Compilation failed.
    )
    goto :EOF
)

echo Error: No C compiler (gcc, cl, clang) found in PATH.
echo Please install MinGW, Visual Studio, or LLVM.
exit /b 1
