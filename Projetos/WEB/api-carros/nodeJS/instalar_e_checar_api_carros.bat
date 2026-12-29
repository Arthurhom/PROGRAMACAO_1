@echo off
rem ----------------------------------------------------------------------------
rem Inicia a API de Carros no Windows com dois cliques.
rem A palavra rem significa comentario: o Windows ignora estas linhas.
rem Os comentarios nao usam simbolos especiais de proposito, porque o Windows
rem pode tentar interpretar alguns deles mesmo dentro de um comentario.
rem ----------------------------------------------------------------------------

rem A primeira linha, echo off, faz o Windows nao mostrar cada comando na tela.

rem Entra na pasta onde este arquivo esta. O trecho dp0 representa a pasta do proprio .bat,
rem e o parametro d permite trocar de unidade, como C ou D. Sem isso, ao abrir o .bat por
rem um atalho, os comandos rodariam na pasta errada e nao achariam o server.js.
cd /d "%~dp0"
title API de Carros

rem Confere se o Node.js esta instalado. O comando where procura o programa e o trecho
rem nul esconde a saida dele. Os dois tracos verticais significam: se falhar, faca o que
rem vem a seguir. Nesse caso mostra a mensagem, espera uma tecla com pause e sai com
rem o codigo 1, que indica erro.
where node >nul 2>nul || (echo Instale o Node.js em https://nodejs.org & pause & exit /b 1)

rem Pergunta se quer baixar as fotos. As teclas validas sao S e N, e depois de 10 segundos
rem a resposta S e escolhida sozinha. O texto entre aspas e a pergunta mostrada na tela.
choice /c SN /t 10 /d S /m "Baixar as fotos dos carros agora (precisa de internet)"
rem Se a resposta foi N, o resultado e 2 e o programa pula para o rotulo iniciar, mais abaixo.
rem Se foi S, segue para a proxima linha e baixa as fotos.
if errorlevel 2 goto :iniciar
node baixar_fotos.js

:iniciar
echo.
echo API em http://127.0.0.1:8000/  (para parar, feche esta janela ou aperte Ctrl+C)
rem Abre o navegador na pagina depois de 3 segundos, para dar tempo do servidor ligar.
rem O comando start com a opcao b faz isso em segundo plano, sem prender esta janela.
start "" /b cmd /c "timeout /t 3 /nobreak >nul & start "" http://127.0.0.1:8000/"
rem Liga o servidor. Ele fica rodando aqui ate voce fechar a janela ou apertar Ctrl+C.
node server.js
rem Se o servidor parar, por exemplo porque a porta esta ocupada, a janela espera uma tecla
rem para voce conseguir ler a mensagem de erro.
pause
