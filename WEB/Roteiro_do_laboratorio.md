# Roteiro do laboratório — Aula 05

**ARA0062 · Desenvolvimento Web em HTML5, CSS, JavaScript e PHP**
Cores, tipografia e o modelo de caixa · cinco passos, ~47 minutos

> **Isto não é entrega.** É a prática que você faz na sua própria cópia, para
> chegar na equipe sabendo escrever a sua parte. A entrega é a do repositório,
> e está em *Atividade em equipe*.

> **Se você se perder na aula, siga por aqui.** Cada passo tem o que digitar,
> **como saber que funcionou** e o que fazer quando não funcionar. Dá para
> fazer sozinho, no seu ritmo, depois da aula.

---

## Antes de começar (2 minutos)

1. Abra **a pasta do projeto inteira** no VS Code — *Arquivo → Abrir Pasta*.
   Não abra só o arquivo solto: várias coisas do editor dependem da pasta.
2. Abra `frontend/index.html` e clique em **Go Live**, no canto inferior
   direito (extensão *Live Server*). O navegador abre e recarrega sozinho a
   cada vez que você salvar.
3. Deixe o VS Code e o navegador **lado a lado**, cada um ocupando metade da
   tela. Você vai olhar para os dois o tempo todo.

**Não tem o projeto?** Você precisa do **ponto de partida**, não do resultado:
copie a pasta `exemplos/05-projeto` **da aula 04** (está no SAVA) e trabalhe
nela. O `05-projeto` **desta** aula é o gabarito — nele os cinco passos já
estão feitos, e não sobraria nada para você fazer. Guarde-o para conferir o
seu no fim.

**Atalhos que vão aparecer:**

| Atalho | O que faz |
|---|---|
| `Ctrl + S` | salva (o Live Server recarrega sozinho) |
| `Ctrl + F5` | recarrega o navegador **ignorando o cache** |
| `Ctrl + F` | procura dentro do arquivo aberto |
| `Ctrl + /` | comenta e descomenta a linha onde está o cursor |

---

# Laboratório 1 — a sua paleta e a sua fonte

**35 minutos · três passos.** No fim, a sua página troca de identidade visual
inteira quando você comenta uma linha.

---

## Passo 1 — a paleta sai das regras e vai para o topo

**~15 minutos.** É o passo mais importante dos cinco: os passos 2 e 3 dependem
dele. Não corra.

**O que você vai fazer:** hoje as cores estão espalhadas pelo `estilo.css`, uma
dentro de cada regra. Elas vão todas para um bloco só, no topo do arquivo, e
as regras passam a *apontar* para lá.

### 1.1 Abra o arquivo

`frontend/css/estilo.css` — o mesmo que você escreveu na aula 04.

### 1.2 Escreva o `:root` no topo

**Antes de qualquer regra**, na primeira linha do arquivo:

```css
:root {
  --principal:       #88005b;  /* cabeçalho, títulos */
  --sobre-principal: #ffffff;  /* texto EM CIMA dela */
  --apoio:           #053e60;  /* botões, destaques  */
  --fundo:           #f4eff2;  /* o fundo da página  */
  --superficie:      #ffffff;  /* cartões, conteúdo  */
  --texto:           #231f20;  /* a cor das letras   */
}
```

Use **as suas cores**, não estas. Estas são as da Newton Paiva, e servem só
para você ver o formato.

> **Dois traços, sempre.** `--principal` para declarar, `var(--principal)`
> para usar. Com um traço só não é variável — é propriedade inventada, e o CSS
> ignora **em silêncio**, sem avisar nada.

> **`--principal` e `--sobre-principal` são coisas diferentes.** Uma é a cor;
> a outra é o texto que fica *em cima* dela. Parece exagero agora; no passo 3
> uma vai clarear e a outra escurecer, e aí uma variável só não daria conta.

### 1.3 Salve e recarregue

**Nada mudou na página — e está certo.** Declarar uma variável não muda nada;
ela só passa a existir. Quem muda a página é o passo seguinte.

### 1.4 Faça as primeiras regras apontarem para lá

Procure o `body` e o `header` no arquivo e troque as cores por `var()`:

```css
body {
  background-color: var(--fundo);
  color: var(--texto);
}

header {
  background-color: var(--principal);
  color: var(--sobre-principal);
}
```

Salve. **Agora sim** a página tem de continuar igual ao que era — porque os
valores são os mesmos. Se ela mudou, algum valor foi digitado errado.

### 1.5 Percorra o resto do arquivo

Do começo ao fim, troque **cada cor solta** por `var(--nome)`. Toda vez que
encontrar uma cor que ainda não tem variável, decida qual é o papel dela e
acrescente-a ao `:root`.

### ✅ Como saber que funcionou

Aperte `Ctrl + F` dentro do `estilo.css` e procure por **`#`**.

O editor mostra quantas ocorrências encontrou. **Devem ser só as do `:root`** —
seis, se você ficou com seis variáveis. Se aparecerem quinze, ainda há cor
solta no meio das regras.

### ❌ Se não funcionou

| O que você vê | A causa quase certa |
|---|---|
| A cor não mudou em lugar nenhum | `var(-principal)` com **um traço** só, ou o `:root` não está no arquivo |
| Pintei o fundo do header e o texto sumiu | faltou o `color`: `background` **não** arrasta a cor das letras junto |
| Uma regra específica não pegou | o nome no `var()` está diferente do nome no `:root` (um `s` a mais, um acento) |
| Mudou tudo menos uma parte | aquela cor ainda está escrita direto na regra — o `Ctrl + F` acha |

---

## Passo 2 — a fonte e a escala de tamanhos

**~10 minutos.**

**O que você vai fazer:** trocar a fonte da página inteira por uma web font, e
pôr os tamanhos de título numa escala.

### 2.1 Escolha a fonte

Abra <https://fonts.google.com>, procure uma fonte (*Poppins*, *Inter*,
*Roboto* e *Montserrat* são apostas seguras) e clique em **Get font**, depois
em **Get embed code**.

Marque **dois pesos apenas**: 400 (normal) e 600 ou 700 (negrito). Cada peso é
um arquivo que o visitante baixa.

### 2.2 Cole o `<link>` no HTML

Em `frontend/index.html`, dentro do `<head>` e **antes** da linha do seu
`estilo.css`:

```html
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link href="https://fonts.googleapis.com/css2?family=Poppins:wght@400;600&display=swap"
      rel="stylesheet">
```

### 2.3 Use a fonte no CSS

Acrescente **uma linha** ao `:root` que você já criou no passo 1 — não crie um
segundo bloco. Repare que a fonte **é uma lista**:

```css
:root {
  --fonte: "Poppins", Arial, sans-serif;   /* <- a linha nova */
  --principal:       #88005b;
  /* ...as seis do passo 1 continuam aqui */
}
```

O último item nunca é uma fonte: é uma **família genérica**. É ela que salva a
página quando não houver internet.

E no `body`:

```css
body {
  font-family: var(--fonte);
  font-size: 1rem;      /* 16px */
  line-height: 1.6;
}
```

### 2.4 Monte a escala

```css
h1 { font-size: 2.5rem;  }   /* 40px */
h2 { font-size: 1.75rem; }   /* 28px */
h3 { font-size: 1.25rem; }   /* 20px */
```

### ✅ Como saber que funcionou

Olhe para o texto: ele mudou de desenho. E afaste-se um metro da tela — você
deve conseguir dizer, **sem ler**, qual é o `h1`, qual é o `h2` e qual é o
`h3`. Se o `h2` e o `h3` parecem iguais, aumente a diferença.

### ❌ Se não funcionou

| O que você vê | A causa quase certa |
|---|---|
| A fonte continua a mesma | o `<link>` não está no `<head>`, ou você está sem internet |
| A fonte continua a mesma, e há internet | faltaram as **aspas** em `"Poppins"` — nome com espaço ou maiúscula precisa delas |
| Tudo mudou, menos os campos do formulário | é o normal: campo de formulário **não herda fonte**. A linha `font-family: inherit` neles resolve — ela já está lá desde a aula 04 |

---

## Passo 3 — o segundo tema

**~10 minutos.** É o passo que paga a pergunta do começo da aula.

**O que você vai fazer:** um arquivo novo, com **uma regra só**, que muda a
aparência da página inteira sem reescrever nenhuma regra.

### 3.1 Crie o arquivo

`frontend/css/tema-noite.css`. Dentro dele, **só isto**:

```css
:root {
  --principal:       #dfa03f;
  --sobre-principal: #1b1016;  /* agora ele inverte */
  --apoio:           #ff8a7a;
  --fundo:           #1b1016;
  --superficie:      #2a1a22;
  --texto:           #f0e8ec;
}
```

Repare: **os mesmos seis nomes** do passo 1, na mesma ordem. Só os valores
mudam. Nenhum `header`, nenhum `h1`, nenhum `button`.

### 3.2 Ligue no HTML

No `<head>` do `index.html`, **depois** do `estilo.css`:

```html
<link rel="stylesheet" href="css/estilo.css">
<link rel="stylesheet" href="css/tema-noite.css">
```

> **A ordem é o que faz funcionar.** Mesmo seletor (`:root`), mesma
> especificidade: ganha o **último**. Se você puser o tema antes, nada muda —
> e essa é a pegadinha campeã deste exercício.

### 3.3 Ligue e desligue

Ponha o cursor na linha do tema e aperte **`Ctrl + /`**. A linha vira
comentário e o tema desliga. Aperte de novo e ele volta.

Faça isso **três ou quatro vezes seguidas**, olhando para o navegador. É a
pergunta do começo da aula sendo respondida na sua tela.

### ✅ Como saber que funcionou

A página inteira troca de cara — cabeçalho, títulos, links, botões, tabela e
formulário — e **você não reescreveu nenhuma regra**.

Depois, confira o contraste do tema novo em
<https://webaim.org/resources/contrastchecker/>. **Tema ilegível não é tema.**

### ❌ Se não funcionou

| O que você vê | A causa quase certa |
|---|---|
| Nada muda ao ligar o tema | o `<link>` do tema está **antes** do `estilo.css` — inverta |
| Nada muda, e a ordem está certa | o caminho do `href` está errado, ou o arquivo tem outro nome |
| Muda quase tudo, mas uma parte fica na cor antiga | aquela regra ainda tem `#hex` escrito direto: volte ao passo 1.5 |
| O texto do cabeçalho ficou ilegível | `--sobre-principal` não inverteu junto com `--principal` |

---

# Laboratório 2 — a página ganha ar

**12 minutos · dois passos.** O objetivo não é terminar: é você ver, na sua
página, a diferença que `padding` e `margin` fazem.

---

## Passo 4 — `border-box` e o respiro

**~7 minutos.**

### 4.1 As três linhas

No `estilo.css`, **logo depois do `:root`**:

```css
*, *::before, *::after {
  box-sizing: border-box;
}
```

**Salve e recarregue agora**, antes de escrever mais nada. Se algum bloco
estava estourando a largura da coluna — e em geral está, por causa dos campos
de formulário com `width: 100%` —, ele para de estourar. Esse é o efeito.

### 4.2 O respiro

```css
main {
  background-color: var(--superficie);
  padding: 1.5rem 2rem;
  border-radius: 8px;
}

section {
  margin-bottom: 2.5rem;
}

h2 {
  margin-top: 0;
  padding-bottom: .5rem;
  border-bottom: 2px solid var(--principal);
}
```

### 4.3 O experimento que ensina

No `main`, troque `padding` por `margin` e recarregue. Depois desfaça.

Você vai ver a cor de fundo **encolher**: o `padding` é espaço de dentro e
recebe a cor do elemento; a `margin` é espaço de fora e é sempre
transparente. É a coisa toda do modelo de caixa em um experimento de dez
segundos.

### ✅ Como saber que funcionou

O texto não encosta mais nas bordas, e há um vão claro entre uma seção e a
seguinte. Se você tem `<br>` no HTML só para dar espaço, **apague agora** —
espaço é trabalho do CSS.

---

## Passo 5 — o menu, do jeito de hoje

**~5 minutos.** É um aperitivo da aula 06.

```css
nav ul {
  list-style: none;
  margin: 0;
  padding: 0;

  display: flex;      /* põe os itens lado a lado */
  flex-wrap: wrap;    /* quebra se faltar espaço  */
  gap: .5rem;         /* o vão ENTRE eles         */
}

nav a {
  display: block;
  padding: .875rem 1rem;
}
```

No `nav li`, o `display: inline-block` da aula 04 pode sair: quem alinha agora
é o `flex` do `<ul>`.

### ✅ Como saber que funcionou

Passe o mouse sobre um item do menu: a área que reage é **o retângulo
inteiro**, não só as letras. Foi o `display: block` no `<a>` que fez isso — sem
ele, o `padding` vertical de um link não empurra nada.

E estreite a janela do navegador: os itens quebram para a linha de baixo em
vez de sumirem. Isso é o `flex-wrap`.

---

## Terminou? Três conferências finais

1. **`Ctrl + F` por `#`** no `estilo.css` — só as linhas do `:root`.
2. **Navegue a página inteira pelo `Tab`**, sem tocar no mouse. Você tem de
   enxergar onde está o foco em todos os campos e botões. Se não enxerga, o
   `:focus` foi apagado por engano.
3. **Ligue o tema escuro e refaça a conferência 2.** Um tema que só funciona
   claro está pela metade.

## Ainda travado?

| O sintoma | A causa quase certa | Conserto |
|---|---|---|
| A cor não mudou em lugar nenhum | `var()` com um traço só, ou `:root` fora do arquivo | dois traços para declarar e para usar |
| Pintei o fundo e o texto sumiu | `background` não arrasta `color` junto | declare as duas cores no mesmo bloco |
| A fonte continua a mesma | o `<link>` não está no `<head>`, ou faltam as aspas | `"Poppins"` com aspas, `<link>` antes do seu `.css` |
| A imagem de fundo não aparece | o caminho parte do `.css`, não do `.html` | de `css/` para `img/` é `../img/foto.jpg` |
| O tema novo não pegou | o `<link>` do tema veio **antes** | inverta a ordem |
| Escrevi e não mudou nada | faltou o `;`, ou uma `{` não foi fechada | conte as chaves; o VS Code colore o par |
| Salvei e continua igual | o navegador está mostrando a versão em cache | `Ctrl + F5` |

E as duas de sempre: **toda declaração termina em `;`**, e **`//` não é
comentário em CSS** — comentário é `/* assim */`.

---

## Onde ver tudo isso resolvido

| Pasta | O que ela mostra |
|---|---|
| `exemplos/01-cores` | frente e fundo, as notações, contraste e as variáveis |
| `exemplos/02-tipografia` | a pilha de fontes, a escala e `px`/`em`/`rem` lado a lado |
| `exemplos/03-caixa` | as quatro camadas, `border-box` e o colapso de margens |
| `exemplos/04-formulario` | a mesma ficha do hotel em **dois temas** |
| `exemplos/05-projeto` | **o gabarito**: o projeto com os cinco passos já feitos. Confira o seu contra ele **depois** de tentar |

Todos os arquivos estão comentados regra a regra.
