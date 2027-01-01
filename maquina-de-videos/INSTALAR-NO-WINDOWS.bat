@echo off
chcp 65001 >nul
setlocal
set "PATH=%USERPROFILE%\.local\bin;%PATH%"
where uv >nul 2>nul || powershell -ExecutionPolicy ByPass -c "irm https://astral.sh/uv/install.ps1 | iex"
where uv >nul 2>nul || (echo Nao consegui instalar o uv. & pause & exit /b 1)
echo.
echo Crie a chave gratis em https://www.pexels.com/api/ e tenha ela copiada.
echo Ao colar, nada aparece na tela. E normal: cole e aperte Enter.
echo.
uv run --no-project --python 3.11 python "%~dp0skills\maquina-de-videos\scripts\gerar.py" --instalar --chave-pexels
if errorlevel 1 (echo. & echo Algo deu errado. Copie a mensagem acima e mande para o Claude.) else (echo. & echo Pronto! Agora peca um video ao Claude.)
pause
