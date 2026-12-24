@echo off
setlocal
cd /d "%~dp0"
title API de Carros

echo ================================================
echo   API de Carros (Node.js) - instalar, testar e iniciar
echo   Pasta: %CD%
echo ================================================
echo.

where node >nul 2>nul
if errorlevel 1 (
    echo ERRO: Node.js nao encontrado. Instale a versao LTS em https://nodejs.org
    pause
    exit /b 1
)
if not exist "server.js" (
    echo ERRO: server.js nao foi encontrado nesta pasta.
    pause
    exit /b 2
)

node --version
echo.
echo Instalando dependencias...
call npm install
if errorlevel 1 goto :ERROR

echo.
echo Rodando os testes...
call npm test
if errorlevel 1 goto :ERROR

echo.
echo Tudo certo. Iniciando a API em http://127.0.0.1:8000/
echo Para parar o servidor, feche esta janela ou aperte Ctrl+C.
echo.
start "" /b cmd /c "timeout /t 3 /nobreak >nul & start "" http://127.0.0.1:8000/"
call npm start

echo.
echo O servidor parou. Se apareceu erro de porta em uso, feche o outro programa ou use: set PORT=3000
pause
exit /b 0

:ERROR
echo.
echo ERRO: uma etapa falhou. Confira a mensagem acima e tente novamente.
pause
exit /b 1
