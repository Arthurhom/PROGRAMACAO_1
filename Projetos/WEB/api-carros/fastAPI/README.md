# API de Carros

API em FastAPI (Python 3.9+) com uma página web para consultar os carros.

## Como rodar

Deixe `api_carros.py` e `index.html` na mesma pasta.

```bash
pip install fastapi uvicorn
uvicorn api_carros:app --reload
```

- Página: http://127.0.0.1:8000/
- Documentação interativa: http://127.0.0.1:8000/docs

## Rotas

| Método | Rota | Descrição | Respostas |
|---|---|---|---|
| GET | `/carros` | Lista os carros | 200 |
| GET | `/carros/{id}` | Busca um carro | 200, 404 |
| GET | `/carros/{id}/imagem` | Desenho do carro (SVG) | 200, 404 |
| POST | `/carros` | Cadastra um carro | 201, 422 |
| PUT | `/carros/{id}` | Substitui os dados | 200, 404, 422 |
| DELETE | `/carros/{id}` | Remove um carro | 204, 404 |

Filtros de `GET /carros`: `marca`, `ano`, `categoria`, `combustivel`, `preco_max`.

## Campos

| Campo | Tipo | Regra |
|---|---|---|
| marca, modelo, cor | texto | obrigatório, não vazio |
| ano | inteiro | de 1886 a 2027 |
| preco | número | maior que 0 |
| categoria | texto | Hatch, Sedã, SUV ou Picape |
| motor, combustivel, cambio | texto | obrigatório |
| potencia_cv | inteiro | maior que 0 |
| portas | inteiro | de 2 a 5 |
| quilometragem | inteiro | 0 ou mais |
| foto_url | texto | opcional |

A resposta inclui também `id` e `imagem_url`.

## Exemplo de cadastro

```bash
curl -X POST http://127.0.0.1:8000/carros -H "Content-Type: application/json" -d '{
  "marca": "Renault", "modelo": "Kwid", "ano": 2024, "cor": "Branco",
  "preco": 72000, "categoria": "Hatch", "motor": "1.0", "potencia_cv": 71,
  "combustivel": "Flex", "cambio": "Manual", "portas": 4, "quilometragem": 5000
}'
```

## Observações

Os dados ficam em memória e se perdem ao reiniciar. Não há autenticação, então não exponha a API na internet.

## Melhores compras (FIPE)

Precisa de `fipe.py`, `melhores.html` e internet. Página: http://127.0.0.1:8000/melhores

`GET /melhores-compras?ano=2024&preco_max=120000&potencia_min=100` ordena pelo menor preço por cv.

- Preços vêm da API Parallelum (tabela mensal), com cache de 12 horas.
- A potência vem da lista `CATALOGO` em `fipe.py`; confira os valores antes de decidir uma compra.
- Limite sem token: 500 consultas por dia. Com token gratuito (variável `FIPE_TOKEN`): 1.000.
