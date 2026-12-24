# Página pessoal — Fulano de Tal

**Assunto:** a página pessoal de um estudante de Sistemas de Informação, onde
quem chega vê quem ele é, o que ele estuda, os horários do semestre e como
entrar em contato.
**Equipe:** Fulano de Tal · Beatriz Andrade Lima · Carlos Nogueira Reis · Daniela Prado Vieira · Eduardo Salles Campos · Fernanda Toledo Ramos
**Disciplina:** ARA0062 — Desenvolvimento Web em HTML5, CSS, JavaScript e PHP
**Centro Universitário Newton Paiva · 2026/2**

> ## ⚠ Este NÃO é o gabarito
>
> Este é o **ponto de partida da aula 05-B**: o projeto no estado em que a
> turma o deixou, com as partes 1 e 2 da aula 05 feitas e **o modelo de caixa
> ainda não**.
>
> Ele existe porque os exemplos da aula 05 estão **completos** — neles os
> cinco passos já foram dados, e não sobraria nada para você fazer.
>
> **Use esta pasta para trabalhar.** Siga o `Roteiro do laboratorio.md` da
> aula 05-B e, só **depois** de tentar, compare o seu resultado com
> `Aulas/Aula 05/exemplos/05-projeto/`, que é o gabarito.

---

## O que já está feito aqui

Tudo o que a aula 05 deu antes de parar:

| Parte | O que ela deixou pronto |
|---|---|
| **1 · Cor** | o `:root` com as onze cores em variáveis de **papel**, e nenhum `#hex` solto no resto do arquivo |
| **2 · Tipografia** | a web font (Poppins) ligada no `<head>`, a pilha com plano B e a escala em `rem` — 2.5 / 1.75 / 1.25 / 1 |
| **Extra** | o segundo tema, em `css/tema-noite.css`, que troca a cara da página redefinindo só o `:root` |

Um `Ctrl + F` por `#` no `estilo.css` acha cores **só dentro do `:root`**.

## O que falta, e é o trabalho de hoje

| Falta | Onde você vai sentir | Passo do roteiro |
|---|---|---|
| **`box-sizing: border-box`** | os campos do formulário estouram a largura do `fieldset`: eles têm `width: 100%` **e** padding, e no modelo padrão o padding soma por fora | 2 |
| **Uma escala de espaço** | percorra o arquivo: 20px, 36px, 28px, 8px, 32px, 14px, 18px, 6px, 5px… números escolhidos um a um, sem sistema nenhum | 3 |
| **O respiro** | não há regra para `section` nem para `p`; as seções usam a margem de fábrica do navegador e o texto fica apertado contra as bordas | 3 |
| **Saber ler o espaço** | dá para ver que "está feio", mas não dá para dizer se um vão é margem ou padding, nem de quem | 1 e 4 |
| **`display` no menu** | o menu funciona (`inline-block` da aula 04), mas você ainda não sabe por que `width` não faz nada num `<a>` | 5 |

O arquivo `frontend/css/estilo.css` marca esses pontos com comentários
começando por **`FALTA AQUI:`**.

---

## Como abrir

1. Abra **a pasta `projeto-ponto-de-partida` inteira** no VS Code
   (*Arquivo → Abrir Pasta*), não só o `frontend/`.
2. Abra `frontend/index.html` e clique em **Go Live** (extensão Live Server).
3. Abra o DevTools com **`F12`** e vá na aba **Computed** — é a ferramenta do
   passo 1.

Sem internet a web font não carrega e a página cai para a segunda fonte da
lista. Ela continua legível — é para isso que a lista existe.

Para ver o segundo tema, tire o comentário da linha do `<link>` no `<head>`
(`Ctrl + /`) e recarregue. Depois devolva o comentário: na entrega ele fica
comentado.

---

## Identidade visual

As decisões abaixo já estão aplicadas em `frontend/css/estilo.css`, todas no
`:root`.

### Paleta

| Papel | Cor | Por que esta |
|---|---|---|
| `--principal` | `#88005b` | o magenta da Newton Paiva: a página é de um aluno da instituição, e o cabeçalho assume isso |
| `--sobre-principal` | `#ffffff` | branco é o único que passa com folga em cima do magenta |
| `--barra` | `#560035` | o mesmo magenta escurecido, para o menu e o rodapé se distinguirem do cabeçalho sem virar outra cor |
| `--sobre-barra` | `#f0d7e6` | rosa-claro em vez de branco puro: a barra é secundária, e o texto dela não deve competir com o `h1` |
| `--apoio` | `#053e60` | o azul institucional, usado onde a informação é técnica — `h3` e cabeçalho da tabela |
| `--realce` | `#dfa03f` | o dourado só aparece no contorno do foco, onde precisa gritar |
| `--fundo` | `#f4eff2` | um cinza com um pingo de magenta, para o cartão branco do conteúdo se destacar |
| `--superficie` | `#ffffff` | o branco do conteúdo, onde mora o texto longo |
| `--texto` | `#231f20` | quase preto, e não preto puro: cansa menos em texto corrido |

**Contraste conferido** em <https://webaim.org/resources/contrastchecker/>:

```
--texto sobre --superficie ......... 16,3:1
--texto sobre --fundo .............. 14,3:1
--principal sobre --superficie ...... 9,6:1
--sobre-principal sobre --principal .. 9,6:1
```

### Tipografia

**Fonte:** `"Poppins"`, com plano B `"Segoe UI", Arial, Helvetica, sans-serif`
**Pesos:** 400 e 600
**Escala:** `h1` 2.5rem · `h2` 1.75rem · `h3` 1.25rem · corpo 1rem

### Segundo tema

**Arquivo:** `frontend/css/tema-noite.css` — um modo escuro. Ele tem **uma
regra só**: o `:root`, com os mesmos nomes de variável e outros valores.

Repare que ele **não conhece espaço**, e vai continuar sem conhecer depois do
laboratório de hoje: espaço é estrutura, não identidade visual.

---

## A estrutura

```
.
├─ README.md                 esta folha de rosto
├─ frontend/                 tudo o que roda no navegador
│   ├─ index.html            NÃO precisa mudar hoje
│   ├─ css/
│   │   ├─ estilo.css        ← é aqui que você trabalha
│   │   └─ tema-noite.css    o segundo tema: só variáveis
│   ├─ js/
│   │   └─ script.js         vazio, por enquanto
│   └─ img/
│       └─ foto.jpg          imagem de espaço reservado; troque pela sua
└─ backend/                  tudo o que roda no servidor
    ├─ config/
    │   └─ conexao.php       vazio até o ciclo 8
    └─ processa-contato.php
```

---

## Quem fez o quê

| Integrante | Parte da folha de estilo |
|---|---|
| Fulano de Tal | o `:root` e o `tema-noite.css` |
| Beatriz Andrade Lima | tipografia: web font, escala e entrelinha |
| Carlos Nogueira Reis | página e conteúdo |
| Daniela Prado Vieira | cabeçalho e menu |
| Eduardo Salles Campos | tabela |
| Fernanda Toledo Ramos | formulário e rodapé |

> Esta tabela é do estado atual. Quando vocês fizerem o laboratório de hoje na
> folha da equipe, acrescentem quem cuidou de cada parte do espaçamento.
