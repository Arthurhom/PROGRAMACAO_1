@echo off
setlocal EnableExtensions
fltmc >nul 2>&1
if errorlevel 1 goto NEED_ADMIN
goto ADMIN_OK

:NEED_ADMIN
echo Solicitando permissoes de Administrador pelo UAC...
set "BAT_PATH=%~f0"
powershell -NoProfile -ExecutionPolicy Bypass -Command "$wd = Split-Path -Parent $env:BAT_PATH; $cmdArgs = '/c ' + [char]34 + [char]34 + $env:BAT_PATH + [char]34 + [char]34; try { Start-Process -FilePath $env:ComSpec -ArgumentList $cmdArgs -WorkingDirectory $wd -Verb RunAs -ErrorAction Stop; exit 0 } catch { exit 1 }"
if errorlevel 1 (
  echo Nao foi possivel obter permissao. O pedido pode ter sido cancelado ou negado.
  pause
)
exit /b

:ADMIN_OK
title Gerenciador Universal de Portas TCP/UDP
color 0B

:MENU
cls
echo ==========================================================
echo          GERENCIADOR DE PORTAS
echo ==========================================================
echo 1. Verificar processos usando uma porta
echo 2. Encerrar processo(s) que estejam usando uma porta TCP/UDP
echo 3. Consultar PID e detalhes de um processo
echo 4. Sair
echo.
set "OP="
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
powershell -NoProfile -Command "$n = 0; if ([int]::TryParse($env:PORT, [ref]$n) -and $n -ge 1 -and $n -le 65535) { exit 0 } else { exit 1 }" >nul 2>&1
if errorlevel 1 (
  echo Porta invalida: informe um numero inteiro de 1 a 65535.
  exit /b 1
)
exit /b 0

:CHECK
cls
call :ASKPORT
if errorlevel 1 (
  pause
  goto MENU
)
echo.
echo === TCP: conexoes que usam a porta informada ===
netstat -ano -p tcp | findstr /R /C:":%PORT%[ ]"
if errorlevel 1 echo Nenhuma entrada TCP encontrada para essa porta.
echo.
echo === UDP: portas locais com essa porta ===
netstat -ano -p udp | findstr /R /C:":%PORT%[ ]"
if errorlevel 1 echo Nenhuma entrada UDP encontrada para essa porta.
echo.
echo Em TCP, procure LISTENING para identificar um servidor escutando.
echo TIME_WAIT, CLOSED ou FIN_WAIT nao significam, por si so, que exista
 echo um servidor escutando. A pesquisa TCP tambem pode mostrar a porta
 echo remota de uma conexao.
echo.
pause
goto MENU

:KILL
cls
echo ATENCAO: esta opcao encerra a forca processos que tenham qualquer
 echo conexao TCP local na porta informada, em qualquer estado, ou endpoint UDP.
echo Isso pode interromper servicos e causar perda ou corrupcao de dados.
echo Os endpoints, processos e caminhos serao mostrados antes da confirmacao.
echo.
call :ASKPORT
if errorlevel 1 (
  pause
  goto MENU
)
echo.
powershell -NoProfile -ExecutionPolicy Bypass -Command ^
 "$port = [int]$env:PORT;" ^
 "$tcp = @(Get-NetTCPConnection -LocalPort $port -ErrorAction SilentlyContinue); $udp = @(Get-NetUDPEndpoint -LocalPort $port -ErrorAction SilentlyContinue);" ^
 "if ($tcp.Count -gt 0) { Write-Host 'Conexoes TCP encontradas (todos os estados):'; $tcp | Select-Object LocalAddress,LocalPort,RemoteAddress,RemotePort,State,OwningProcess | Format-Table -AutoSize };" ^
 "if ($udp.Count -gt 0) { Write-Host 'Endpoints UDP encontrados:'; $udp | Select-Object LocalAddress,LocalPort,OwningProcess | Format-Table -AutoSize };" ^
 "$ids = @($tcp | ForEach-Object { $_.OwningProcess }); $ids += @($udp | ForEach-Object { $_.OwningProcess }); $ids = @($ids | Where-Object { [int]$_ -gt 0 } | Sort-Object -Unique);" ^
 "if ($ids.Count -eq 0) { Write-Host ('Nenhum processo encerravel encontrado usando a porta ' + $port); exit 0 };" ^
 "foreach ($id in $ids) { $p = Get-CimInstance Win32_Process -Filter ('ProcessId=' + $id) -ErrorAction SilentlyContinue; if ($p) { Write-Host ('PID: ' + $id + ' | Processo: ' + $p.Name + ' | Caminho: ' + $p.ExecutablePath) } else { Write-Host ('PID: ' + $id + ' | Detalhes indisponiveis') } };" ^
 "$confirm = Read-Host 'Digite SIM para encerrar esses processo(s)'; if ($confirm -cne 'SIM') { Write-Host 'Cancelado.'; exit 0 };" ^
 "foreach ($id in $ids) { try { Stop-Process -Id $id -Force -ErrorAction Stop; Write-Host ('PID ' + $id + ' encerrado.') } catch { Write-Host ('Falha ao encerrar PID ' + $id + ': ' + $_.Exception.Message) } }"
echo.
echo Se houver erro de permissao, execute o BAT como Administrador.
pause
goto MENU

:PROCESS
cls
set "PID="
set /p "PID=Digite o PID para consultar: "
if not defined PID goto MENU
powershell -NoProfile -Command ^
 "$id = 0; if (-not [int]::TryParse($env:PID, [ref]$id) -or $id -le 0) { Write-Host 'PID invalido.'; exit 1 };" ^
 "$p = Get-CimInstance Win32_Process -Filter ('ProcessId=' + $id) -ErrorAction SilentlyContinue;" ^
 "if ($null -eq $p) { Write-Host 'Processo nao encontrado.' } else { $p | Select-Object ProcessId,Name,ExecutablePath,CommandLine | Format-List };" ^
 "$services = @(Get-CimInstance Win32_Service -Filter ('ProcessId=' + $id) -ErrorAction SilentlyContinue);" ^
 "if ($services.Count -gt 0) { Write-Host 'Servico(s) do Windows associado(s) ao processo:'; $services | Select-Object Name,DisplayName,State,StartMode,PathName | Format-List } else { Write-Host 'Nenhum servico do Windows encontrado para esse PID.'; Write-Host 'Se os detalhes estiverem vazios, execute este BAT como Administrador e consulte novamente.' }"
echo.
pause
goto MENU
