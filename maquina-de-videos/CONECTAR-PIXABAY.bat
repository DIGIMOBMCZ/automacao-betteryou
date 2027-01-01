@echo off
chcp 65001 >nul
setlocal
set "PATH=%USERPROFILE%\.local\bin;%PATH%"
echo Copie a sua chave em https://pixabay.com/api/docs/ (entre na conta e procure "key").
echo Ao colar, nada aparece na tela. E normal: cole com o botao direito e aperte Enter.
echo.
uv run --no-project --python 3.11 python "%~dp0skills\maquina-de-videos\scripts\gerar.py" --chave-pixabay
if errorlevel 1 (echo. & echo Algo deu errado. Mande um print para o Claude, sem mostrar a chave.) else (echo. & echo Pixabay conectado!)
pause
