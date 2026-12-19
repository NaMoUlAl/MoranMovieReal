@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>nul
if errorlevel 1 (
  echo ERROR: CMake no esta instalado o no esta en PATH.
  pause
  exit /b 1
)
where git >nul 2>nul
if errorlevel 1 (
  echo ERROR: Git no esta instalado o no esta en PATH.
  pause
  exit /b 1
)
echo Configurando MoranMovie para Windows 64-bit...
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
if errorlevel 1 goto error
echo Compilando VST3 y aplicacion independiente...
cmake --build build --config Release --parallel
if errorlevel 1 goto error
echo.
echo Compilacion finalizada. Busca los archivos en:
echo %CD%\build\MoranMovie_artefacts\Release\
pause
exit /b 0
:error
echo.
echo La compilacion fallo. Revisa los mensajes anteriores.
pause
exit /b 1
