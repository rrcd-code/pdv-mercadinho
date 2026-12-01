@echo off
REM Compila o PDV Mercadinho no Windows (MinGW). Uso: build.bat
if not exist build mkdir build
gcc -std=c99 -Wall -Wextra -pedantic -Iinclude src\*.c -o build\pdv.exe
if errorlevel 1 (
    echo.
    echo Falha na compilacao.
    exit /b 1
)
echo Compilado com sucesso: build\pdv.exe
