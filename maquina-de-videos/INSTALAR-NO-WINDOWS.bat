@echo off
chcp 65001 >nul
setlocal
set "PATH=%USERPROFILE%\.local\bin;%PATH%"
where uv >nul 2>nul || powershell -ExecutionPolicy ByPass -c "irm https://astral.sh/uv/install.ps1 | iex"
where uv >nul 2>nul || (echo Nao consegui instalar o uv. & pause & exit /b 1)
echo.
echo Instalando o motor. Pode levar alguns minutos.
uv run --no-project --python 3.11 python "%~dp0skills\maquina-de-videos\scripts\gerar.py" --instalar
if errorlevel 1 (echo. & echo Algo deu errado. Copie a mensagem acima e mande para o Claude.) else (echo. & echo Pronto! Agora peca um video ao Claude.)
pause
