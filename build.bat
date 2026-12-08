@echo off
REM ==========================================================
REM  Compila o IFSP Duelo de Cartas com g++ (MinGW) + Raylib
REM  Uso: de dois cliques, ou no terminal:  .\build.bat
REM  Para compilar E abrir o jogo:          .\build.bat run
REM ==========================================================
setlocal
cd /d "%~dp0"

REM Procura o g++: primeiro no PATH, depois na pasta onde o winget instala o WinLibs
where g++ >nul 2>nul
if errorlevel 1 (
    for /d %%D in ("%LOCALAPPDATA%\Microsoft\WinGet\Packages\BrechtSanders.WinLibs*") do (
        if exist "%%D\mingw64\bin\g++.exe" set "PATH=%%D\mingw64\bin;%PATH%"
    )
)
where g++ >nul 2>nul
if errorlevel 1 (
    echo [ERRO] g++ nao encontrado. Instale com:
    echo        winget install BrechtSanders.WinLibs.POSIX.UCRT
    goto :fim_erro
)

if not exist "raylib\include\raylib.h" (
    echo [ERRO] Pasta raylib\ nao encontrada ao lado do build.bat.
    goto :fim_erro
)

echo Compilando...
g++ main.cpp -o DueloDeCartas.exe -std=c++17 -O2 -Wall -Wextra -Wno-unused-parameter ^
    -Iraylib\include -Lraylib\lib ^
    -lraylib -lopengl32 -lgdi32 -lwinmm ^
    -static -static-libgcc -static-libstdc++ -mwindows
if errorlevel 1 (
    echo [ERRO] Falha na compilacao.
    goto :fim_erro
)
echo OK! DueloDeCartas.exe gerado.

if /i "%~1"=="run" (
    start "" DueloDeCartas.exe
    exit /b 0
)
exit /b 0

:fim_erro
REM Segura a janela para dar tempo de ler o erro
pause
exit /b 1
