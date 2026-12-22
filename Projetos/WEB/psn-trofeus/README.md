# Troféus PSN

Site simples, que roda no seu computador, para ver e exportar os troféus da sua conta PlayStation.

Feito com **Python** (Flask e pandas), **HTML**, **CSS** e **JavaScript**.

> Projeto não oficial. A Sony não tem API pública de troféus: o código usa a biblioteca
> [PSNAWP](https://github.com/isFakeAccount/psnawp), que acessa a PSN do mesmo jeito que o app do celular.
> Use só com a sua conta.

## O que ele faz

- Mostra nome da conta, nível, quantidade de troféus e gráficos simples.
- Lista todos os jogos com progresso, com busca e filtros.
- Ao clicar em um jogo, mostra os troféus dele (e os que ainda faltam, dos mais fáceis aos mais difíceis).
- Exporta os troféus de todos os jogos para Excel ou CSV.

## Como usar (Windows)

1. Instale o **Python 3.11 ou mais novo**: https://www.python.org/downloads/
   (na instalação, marque **Add python.exe to PATH**).
2. Coloque esta pasta em um lugar seu, por exemplo `C:\Users\SeuNome\psn-trofeus`
   (não use `C:\Windows\System32`).
3. Dê dois cliques em **iniciar.bat**.

Na primeira vez ele instala as bibliotecas e pede o seu **NPSSO**. Depois disso o site abre
sozinho no navegador, em `http://localhost:5000`. Para parar, feche a janela preta.

### Como pegar o NPSSO

O NPSSO é um código que prova para a PSN que você está logado.

1. Entre em https://www.playstation.com e faça login.
2. No **mesmo navegador**, abra https://ca.account.sony.com/api/v1/ssocookie
3. Copie só o valor que aparece depois de `npsso` (são 64 caracteres) e cole no iniciar.bat.

Ele fica salvo no arquivo `npsso.txt`. **É como uma senha: não compartilhe esse arquivo.**
Quando o código expirar (depois de algumas semanas), apague o `npsso.txt` e rode o iniciar.bat de novo.

### Sem o iniciar.bat (qualquer sistema)

```
pip install -r requirements.txt
python app.py
```

Crie antes um arquivo `npsso.txt` com o seu NPSSO dentro.

## Como o código está organizado

```
app.py            as rotas do site (qual página ou arquivo cada endereço devolve)
psn.py            conversa com a PSN (único arquivo que usa a biblioteca psnawp)
dados.py          prepara as tabelas e os números com pandas
exportar.py       monta os arquivos Excel e CSV (pandas + openpyxl)

templates/        HTML (o Flask preenche os dados nele)
  base.html         estrutura comum das páginas
  index.html        página principal, montada com as partes abaixo
  erro.html         página mostrada quando a PSN dá erro
  partes/           conta, indicadores, graficos, jogos e detalhe

static/css/       base.css, dashboard.css e tabela.css
static/js/        JavaScript, um arquivo para cada tarefa
  main.js           liga tudo
  filtros.js        busca e filtros da tabela de jogos
  detalhe.js        mostra os troféus de um jogo ao clicar nele
  exportar.js       botões de baixar Excel e CSV
  utils.js          função pequena usada por mais de um arquivo
```

Para entender o fluxo, leia nesta ordem: `app.py`, `psn.py`, `dados.py`, `templates/index.html`
e `static/js/main.js`.

Resumindo o caminho de uma página:

1. O navegador pede `/`. O `app.py` pede os dados ao `psn.py`.
2. O `dados.py` organiza os dados em tabelas, e o Flask preenche os templates HTML.
3. No navegador, o JavaScript faz os filtros funcionarem e, ao clicar em um jogo, pede
   `/api/jogos/<id>/trofeus` ao Python para mostrar os troféus.

## Coisas para saber

- **É lento.** A biblioteca espera 3 segundos entre cada consulta à PSN, para não ser bloqueada.
  A primeira abertura da página leva alguns segundos, e a **exportação leva cerca de 6 segundos por
  jogo** (com 100 jogos, uns 10 minutos). O andamento aparece na janela preta.
- Os dados ficam guardados na memória enquanto o programa está aberto. Clique em **Atualizar dados**
  para consultar a PSN de novo.
- Troféus de PS3, PS4 e Vita só aparecem se o console já os enviou para a PSN.

## Problemas comuns

| Mensagem | O que fazer |
|---|---|
| "Python nao encontrado" | Instale o Python e marque **Add python.exe to PATH**. |
| "precisa do Python 3.11" | Instale uma versão mais nova; a biblioteca da PSN exige isso. |
| Erro de autenticação / NPSSO | O NPSSO expirou ou estava errado. Apague o `npsso.txt` e rode o iniciar.bat. |
| `invalid_grant` ao abrir o link do NPSSO | Faça login no playstation.com antes, no mesmo navegador. |
| "Address already in use" | Já existe uma janela do programa aberta. Feche-a. |
