@echo off
setlocal
cd /d "%~dp0"
title Instalar e checar API de Carros

echo ================================================
echo   API de Carros - instalar e checar
echo   Pasta: %CD%
echo ================================================
echo.

if not exist "api_carros.py" (
    echo ERRO: api_carros.py nao foi encontrado nesta pasta.
    echo Deixe este BAT junto com api_carros.py e fipe.py.
    pause
    exit /b 2
)
if not exist "fipe.py" (
    echo ERRO: fipe.py nao foi encontrado. api_carros.py importa esse modulo.
    pause
    exit /b 2
)

where py >nul 2>nul
if not errorlevel 1 (
    set "PYTHON_CMD=py -3"
) else (
    where python >nul 2>nul
    if errorlevel 1 (
        echo ERRO: Python 3 nao encontrado. Instale-o e habilite Add Python to PATH.
        pause
        exit /b 1
    )
    set "PYTHON_CMD=python"
)

if not exist ".venv\Scripts\python.exe" (
    echo Criando ambiente virtual .venv...
    %PYTHON_CMD% -m venv .venv
    if errorlevel 1 goto :ERROR
)
set "VENV_PY=.venv\Scripts\python.exe"

"%VENV_PY%" --version
if errorlevel 1 goto :ERROR

echo.
echo Instalando dependencias da API e ferramenta de teste...
"%VENV_PY%" -m pip install --upgrade pip
if errorlevel 1 goto :ERROR
"%VENV_PY%" -m pip install --upgrade fastapi uvicorn httpx
if errorlevel 1 goto :ERROR

echo.
echo Verificando sintaxe Python...
"%VENV_PY%" -m compileall -q api_carros.py fipe.py
if errorlevel 1 goto :ERROR

echo Testando inicializacao da aplicacao e endpoints...
"%VENV_PY%" -c "from fastapi.testclient import TestClient; from api_carros import app; c=TestClient(app); r=c.get('/carros'); assert r.status_code == 200, r.text; assert len(r.json()) == 12, len(r.json()); print('OK: GET /carros retornou', len(r.json()), 'carros'); r=c.get('/carros/1/imagem'); assert r.status_code == 200 and 'image/svg+xml' in r.headers.get('content-type',''), r.status_code; print('OK: endpoint de imagem respondeu')"
if errorlevel 1 goto :ERROR

echo.
if not exist "index.html" echo AVISO: index.html nao encontrado; a pagina inicial / nao funcionara ate esse arquivo ser adicionado.
if not exist "melhores.html" echo AVISO: melhores.html nao encontrado; a pagina /melhores nao funcionara ate esse arquivo ser adicionado.
echo.
echo Tudo certo. Para iniciar a API, execute:
echo   .venv\Scripts\python.exe -m uvicorn api_carros:app --reload
echo Depois acesse http://127.0.0.1:8000/docs
echo.
pause
exit /b 0

:ERROR
echo.
echo ERRO: uma etapa falhou. Confira a mensagem acima e tente novamente.
pause
exit /b 1
