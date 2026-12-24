# API de Carros (Node.js)

API em Express (Node.js 18 ou superior) com uma página web para consultar os carros.

## Como rodar

```bash
npm install
npm start
```

- Página: http://127.0.0.1:8000/
- Outra porta: `PORT=3000 npm start` (no Windows PowerShell: `$env:PORT=3000; npm start`)
- Testes: `npm test`
- Reiniciar sozinho ao editar o código: `npm run dev`

No Windows, dê dois cliques no `instalar_e_checar_api_carros.bat`: ele instala as dependências, roda os testes, inicia a API (`npm start`) e abre a página no navegador. Se algum teste falhar, a API não inicia.

## Rotas

| Método | Rota | Descrição | Respostas |
|---|---|---|---|
| GET | `/carros` | Lista os carros | 200, 422 |
| GET | `/carros/{id}` | Busca um carro | 200, 404, 422 |
| GET | `/carros/{id}/imagem` | Desenho do carro (SVG) | 200, 404 |
| POST | `/carros` | Cadastra um carro | 201, 422 |
| PUT | `/carros/{id}` | Substitui os dados | 200, 404, 422 |
| DELETE | `/carros/{id}` | Remove um carro | 204, 404 |

Filtros de `GET /carros`: `marca`, `ano`, `decada` (ex.: `1970`), `categoria`, `combustivel` `paga_ipva` (`true` ou `false`) e `zero_a_cem_max` (segundos). Exemplo: `/carros?decada=1980&paga_ipva=false`; `/carros?zero_a_cem_max=5` lista os que chegam a 100 km/h em até 5 s.

Erros de validação voltam com status 422 e uma lista em `detail`, por exemplo `[{"campo": "ano", "erro": "esperado inteiro de 1886 a 2027"}]`.

## Campos

| Campo | Tipo | Regra |
|---|---|---|
| marca, modelo, cor | texto | obrigatório, não vazio |
| ano | inteiro | de 1886 a 2027 |
| categoria | texto | Hatch, Sedã, SUV, Picape, Esportivo ou Utilitário (outros valores usam o desenho de hatch) |
| motor, combustivel, cambio | texto | obrigatório |
| potencia_cv | inteiro | maior que 0 |
| portas | inteiro | de 2 a 5 |
| quilometragem | inteiro | 0 ou mais |
| zero_a_cem | número | opcional, segundos de 0 a 100 km/h, maior que 0 (ou null) |
| foto_url | texto | opcional, link de uma foto sua; tem prioridade sobre as fotos baixadas |

A resposta inclui também `id`, `imagem_url`, `decada`, `paga_ipva` e `ipva_motivo`. Os carros não têm preço.

## Fotos

Sem nenhuma foto, cada carro mostra um desenho (SVG) gerado pela API. Para usar fotos reais:

```bash
npm run fotos
```

O script `baixar_fotos.js` procura cada carro na Wikimedia Commons e salva em `fotos/<id>.jpg`, com os créditos em `fotos/creditos.json`. Precisa de internet, leva uns 2 minutos (1 busca por segundo) e só baixa as que faltam; use `npm run fotos -- --refazer` para baixar tudo de novo.

- **Confira as fotos.** A busca é pelo nome e pode trazer o modelo ou o ano errado. Se uma estiver errada, apague o arquivo ou troque pela sua, com o mesmo nome (`fotos/<id>.jpg`).
- **Créditos.** As fotos da Commons costumam exigir crédito do autor (CC BY-SA, por exemplo). A página mostra o crédito, e a API devolve `foto_credito`. Mantenha isso se for publicar.
- **Ordem de prioridade:** `foto_url` do carro, depois `fotos/<id>.jpg`, depois o desenho. O `imagem_url` já aponta para o que existir.

## IPVA

`paga_ipva` é calculado, não cadastrado, com a regra de **Minas Gerais** para o ano de 2027:

- Passeio, caminhonete e misto com 20 anos ou mais de fabricação são isentos (imunidade nacional da EC 137/2025). Para 2027, isso vale para carros de 2007 ou anteriores.
- Elétricos e híbridos pagam em MG, salvo os novos fabricados no estado.
- Os demais pagam.

Outros estados têm regras próprias para elétricos, e o ano de referência pode ser trocado com a variável `ANO_IPVA`. Para mudar a regra, edite a função `ipva` em `server.js`. Confirme sempre na Secretaria da Fazenda do seu estado.

## Sobre os dados

A API traz 72 carros de 22 marcas, de 1971 a 2024. Cor e quilometragem são inventadas, e as potências e os tempos de 0 a 100 km/h são aproximados, de memória e sem medição própria (`null` quando não há dado confiável: 2CV, BR-800 e Ora 03) e servem como exemplo. Em carros antigos, a potência pode estar em medida bruta (SAE) ou líquida (DIN), conforme a fonte.

## Exemplo de cadastro

```bash
curl -X POST http://127.0.0.1:8000/carros -H "Content-Type: application/json" -d '{
  "marca": "Renault", "modelo": "Kwid", "ano": 2024, "cor": "Branco",
  "categoria": "Hatch", "motor": "1.0", "potencia_cv": 71,
  "combustivel": "Flex", "cambio": "Manual", "portas": 4, "quilometragem": 5000
}'
```

## Observações

Os dados ficam em memória e se perdem ao reiniciar. Não há autenticação, então não exponha a API na internet. A documentação interativa `/docs` da versão em Python não existe nesta versão; use esta tabela.
