@echo off
setlocal EnableDelayedExpansion
chcp 65001 >nul
cd /d "%~dp0"
title Trofeus PSN

rem --- 1. Procura o Python (o "py" vem junto com o instalador do python.org) ---
set PY=py
where py >nul 2>&1 || set PY=python
where %PY% >nul 2>&1
if errorlevel 1 (
  echo Python nao encontrado.
  echo Instale o Python 3.11 ou mais novo em https://www.python.org/downloads/
  echo e marque a opcao "Add python.exe to PATH" na instalacao.
  pause
  exit /b
)

%PY% -c "import sys; sys.exit(0 if sys.version_info >= (3, 11) else 1)"
if errorlevel 1 (
  echo Este projeto precisa do Python 3.11 ou mais novo. Versao encontrada:
  %PY% --version
  pause
  exit /b
)

rem --- 2. Instala as bibliotecas se ainda nao estiverem instaladas ---
%PY% -c "import flask, pandas, openpyxl, psnawp_api" >nul 2>&1
if errorlevel 1 (
  echo Instalando as bibliotecas ^(so na primeira vez^)...
  %PY% -m pip install -r requirements.txt
  if errorlevel 1 (
    echo Erro ao instalar as bibliotecas.
    pause
    exit /b
  )
)

rem --- 3. Pede o NPSSO se o arquivo npsso.txt ainda nao existir ---
if not exist npsso.txt (
  echo.
  echo Falta o NPSSO ^(e como a sua senha da PSN, nao compartilhe^). Para pegar:
  echo   1. Entre em playstation.com e faca login
  echo   2. No mesmo navegador, abra https://ca.account.sony.com/api/v1/ssocookie
  echo   3. Copie so o valor que aparece depois de "npsso"
  echo.
  set /p NPSSO=Cole o NPSSO aqui: 
  >npsso.txt (echo !NPSSO!)
)

rem --- 4. Inicia o site (abre o navegador sozinho) ---
echo.
echo Iniciando... Para parar, feche esta janela ou aperte Ctrl+C.
%PY% app.py
pause
