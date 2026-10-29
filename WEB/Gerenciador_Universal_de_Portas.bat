@echo off
setlocal EnableExtensions
title Gerenciador Universal de Portas TCP/UDP
color 0B

:MENU
cls
echo ==========================================================
echo          GERENCIADOR DE PORTAS
echo ==========================================================
echo 1. Verificar processos usando uma porta
echo 2. Encerrar processo(s) que estejam escutando em uma porta TCP
echo 3. Consultar PID e detalhes de um processo
echo 4. Sair
echo.
set /p "OP=Escolha uma opcao: "

if "%OP%"=="1" goto CHECK
if "%OP%"=="2" goto KILL
if "%OP%"=="3" goto PROCESS
if "%OP%"=="4" exit /b
goto MENU

:ASKPORT
set "PORT="
set /p "PORT=Digite a porta (1 a 65535): "
if not defined PORT (
  echo Porta nao informada.
  exit /b 1
)
for /f "delims=0123456789" %%A in ("%PORT%") do (
  echo Porta invalida: use apenas numeros.
  exit /b 1
)
if %PORT% LSS 1 (
  echo A porta deve ser maior que zero.
  exit /b 1
)
if %PORT% GTR 65535 (
  echo A porta deve ser no maximo 65535.
  exit /b 1
)
exit /b 0

:CHECK
cls
call :ASKPORT
if errorlevel 1 pause & goto MENU
echo.
echo === TCP: conexoes e portas locais com essa porta ===
netstat -ano -p tcp | findstr /R /C:":%PORT%[ ]"
echo.
echo === UDP: portas locais com essa porta ===
netstat -ano -p udp | findstr /R /C:":%PORT%[ ]"
echo.
echo Nota: para saber se um servidor TCP esta ocupando a porta,
echo procure LISTENING. TIME_WAIT/CLOSED/FIN_WAIT nao significam
echo necessariamente que exista um servidor escutando.
echo.
pause
goto MENU

:KILL
cls
echo ATENCAO: esta opcao encerra processos TCP que estejam escutando
echo na porta informada. Pode interromper servicos e causar perda
echo de trabalho nao salvo. UDP nao tem estado LISTENING.
echo.
call :ASKPORT
if errorlevel 1 pause & goto MENU
echo.
powershell -NoProfile -ExecutionPolicy Bypass -Command ^
 "$port = [int]'%PORT%';" ^
 "$rows = @(Get-NetTCPConnection -LocalPort $port -State Listen -ErrorAction SilentlyContinue | Select-Object -ExpandProperty OwningProcess -Unique);" ^
 "if ($rows.Count -eq 0) { Write-Host ('Nenhum processo TCP LISTENING encontrado na porta ' + $port); exit 0 };" ^
 "foreach ($id in $rows) { $p = Get-CimInstance Win32_Process -Filter ('ProcessId=' + $id) -ErrorAction SilentlyContinue; Write-Host ('PID: ' + $id + ' | Processo: ' + $p.Name + ' | Caminho: ' + $p.ExecutablePath) };" ^
 "$confirm = Read-Host 'Digite SIM para encerrar esses processo(s)'; if ($confirm -cne 'SIM') { Write-Host 'Cancelado.'; exit 0 };" ^
 "foreach ($id in $rows) { try { Stop-Process -Id $id -Force -ErrorAction Stop; Write-Host ('PID ' + $id + ' encerrado.') } catch { Write-Host ('Falha ao encerrar PID ' + $id + ': ' + $_.Exception.Message) } }"
echo.
echo Se houver erro de permissao, execute o BAT como Administrador.
pause
goto MENU

:PROCESS
cls
set "PID="
set /p "PID=Digite o PID para consultar: "
if not defined PID goto MENU
powershell -NoProfile -ExecutionPolicy Bypass -Command ^
 "$id = 0; if (-not [int]::TryParse('%PID%', [ref]$id) -or $id -le 0) { Write-Host 'PID invalido.'; exit 1 }; " ^
 "$p = Get-CimInstance Win32_Process -Filter ('ProcessId=' + $id) -ErrorAction SilentlyContinue; " ^
 "if ($null -eq $p) { Write-Host 'Processo nao encontrado.' } else { $p | Select-Object ProcessId,Name,ExecutablePath,CommandLine | Format-List }"
echo.
pause
goto MENU
