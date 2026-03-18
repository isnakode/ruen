@echo off
REM run.bat [set|build|debug|release]

IF "%1"=="" (
    echo Gunakan: run.bat [set|build|debug|release]
    goto :eof
)

IF /I "%1"=="conf" (
    echo Menjalankan CMake set...
    cmake -B build
    goto :eof
)

IF /I "%1"=="b" (
    echo Menjalankan CMake build...
    cmake --build build
    goto :eof
)

IF /I "%1"=="d" (
    if exist build\debug\ruen.exe (
        echo Menjalankan debug executable...
        build\debug\ruen.exe
    ) else (
        echo File build\debug\ruen.exe tidak ditemukan!
    )
    goto :eof
)

IF /I "%1"=="r" (
    if exist build\release\ruen.exe (
        echo Menjalankan release executable...
        build\release\ruen.exe
    ) else (
        echo File build\release\ruen.exe tidak ditemukan!
    )
    goto :eof
)

echo Argumen tidak dikenal: %1
echo Gunakan: run.bat [set|build|debug|release]