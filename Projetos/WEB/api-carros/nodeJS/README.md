# API de Carros (Node.js)

API em Node.js puro (sem bibliotecas) com 69 carros de 1971 a 2024 e uma página para consultá-los.

## Como rodar

Precisa do Node.js 18 ou superior.

```bash
node server.js
```

(`npm start` faz o mesmo.) Não há nada para instalar. Abra http://127.0.0.1:8000/. No Windows, o `instalar_e_checar_api_carros.bat` inicia a API e oferece baixar as fotos antes.

## Arquivos

| Arquivo | Para que serve |
|---|---|
| `server.js` | Liga o servidor e encaminha cada pedido para a rota certa |
| `rotas.js` | A lista de rotas: qual endereço chama qual função |
| `rotas_carros.js` | O que cada rota de `/carros` faz (listar, cadastrar, editar, apagar, desenho) |
| `rotas_arquivos.js` | Entrega a página inicial e as fotos |
| `filtros.js` | Os filtros de `GET /carros` |
| `regras.js` | O que é calculado na hora: década, IPVA e qual imagem usar |
| `banco.js` | Guarda os carros em memória |
| `web.js` | Funções de apoio para ler o pedido e montar a resposta |
| `config.js` | Porta, pasta das fotos e ano do IPVA |
| `carros.json` | Os dados dos carros (edite aqui para mudar ou incluir carros) |
| `desenho.js` | O desenho usado quando o carro não tem foto |
| `baixar_fotos.js` | Baixa fotos da Wikimedia Commons (`node baixar_fotos.js`) |
| `index.html` | A página |

## Os dois arquivos que não podem ter comentários

O formato JSON não permite comentários, então `carros.json` e `package.json` são explicados aqui.

**`carros.json`** é uma lista com um carro por linha. Cada carro tem:

| Campo | O que é |
|---|---|
| `id` | Número fixo do carro. É gravado no arquivo (e não calculado pela posição na lista) de propósito: assim, remover um carro não muda o número dos outros, e as fotos `fotos/<id>.jpg` continuam no carro certo. Ao incluir um carro, use um número que ainda não exista. |
| `marca`, `modelo`, `ano`, `cor`, `categoria`, `motor`, `combustivel`, `cambio` | Texto, exceto `ano`, que é número. |
| `potencia_cv`, `portas` | Números. |
| `zero_a_cem` | Segundos de 0 a 100 km/h. `null` significa "sem dado confiável". |

**`package.json`** descreve o projeto para o Node. O que importa:

- `"scripts"` cria atalhos: `npm start` roda `node server.js`, `npm run dev` roda o servidor reiniciando sozinho a cada alteração nos arquivos (`--watch`), e `npm run fotos` roda o baixador de fotos.
- `"engines"` informa que é preciso o Node 18 ou mais novo (o baixador usa o `fetch`, que só vem pronto a partir dessa versão).
- Não existe a parte `"dependencies"`, porque o projeto não usa nenhuma biblioteca.

## Rotas

| Método | Rota | O que faz |
|---|---|---|
| GET | `/carros` | Lista os carros (com filtros) |
| GET | `/carros/{id}` | Mostra um carro |
| POST | `/carros` | Cadastra um carro |
| PUT | `/carros/{id}` | Substitui os dados de um carro |
| DELETE | `/carros/{id}` | Remove um carro |
| GET | `/carros/{id}/imagem` | Desenho do carro (SVG) |

Filtros de `GET /carros`: `marca`, `categoria`, `combustivel`, `ano`, `decada` (ex.: `1970`), `paga_ipva` (`true` ou `false`) e `zero_a_cem_max` (segundos). Exemplo: `/carros?decada=1980&paga_ipva=false`.

Erros: `404` se o carro não existe e `400` se faltar algum campo no cadastro.

## Campos de um carro

Obrigatórios: `marca`, `modelo`, `ano`, `cor`, `categoria`, `motor`, `potencia_cv`, `combustivel`, `cambio`, `portas`.
Opcionais: `zero_a_cem` (segundos de 0 a 100 km/h) e `foto_url` (link de uma foto sua).

A API não confere tipos nem faixas de valores: envie números como números.

```bash
curl -X POST http://127.0.0.1:8000/carros -H "Content-Type: application/json" -d '{
  "marca": "Renault", "modelo": "Kwid", "ano": 2024, "cor": "Branco",
  "categoria": "Hatch", "motor": "1.0", "potencia_cv": 71,
  "combustivel": "Flex", "cambio": "Manual", "portas": 4
}'
```

A resposta traz também `id`, `decada`, `paga_ipva`, `ipva_motivo`, `imagem_url` e `foto_credito`.

## IPVA

`paga_ipva` é calculado com a regra de Minas Gerais para 2027: 20 anos ou mais de fabricação é isento (EC 137/2025), e elétricos e híbridos pagam, salvo os novos fabricados no estado. Outros estados têm regras próprias; para mudar, edite a função `ipva` em `regras.js` e o `ANO_IPVA` em `config.js`, e confirme na Secretaria da Fazenda.

## Fotos

Sem foto, o carro mostra um desenho. Para baixar fotos reais:

```bash
node baixar_fotos.js
```

O script salva em `fotos/<id>.jpg` e guarda os créditos em `fotos/creditos.json` (as fotos da Commons exigem crédito, que a página mostra). Leva alguns minutos, porque a Wikimedia limita o ritmo dos pedidos (erro 429); se ela bloquear, espere uns 10 minutos e rode de novo, pois o que já foi baixado fica salvo. Se quiser, defina seu e-mail em `FOTOS_CONTATO` para se identificar a ela.

A busca é pelo nome e pode errar. **Confira as fotos**: para trocar uma, apague `fotos/<id>.jpg` e rode o comando de novo, ou coloque a sua com o mesmo nome. O `id` de cada carro é fixo no `carros.json`, então remover um carro não muda a foto dos outros.

## Observações

Os dados cadastrados pela API ficam só na memória e somem ao reiniciar. Potências e tempos de 0 a 100 km/h são aproximados. Não há autenticação, então não exponha a API na internet.
