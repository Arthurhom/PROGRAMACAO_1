// =============================================================================
// rotas_carros.js: o que cada rota de /carros faz
// =============================================================================
// Cada função abaixo trata UM tipo de pedido (listar, cadastrar, editar...). Todas recebem
// um único objeto "ctx" (contexto) com tudo o que o pedido trouxe:
//   res   = o objeto para responder
//   q     = os filtros da URL (o que vem depois do ? em /carros?marca=fiat)
//   param = o pedaço variável do endereço (o 45 em /carros/45)
//   corpo = o JSON enviado em POST e PUT, já convertido em objeto
// Usar um objeto só (em vez de vários parâmetros) permite cada função pegar apenas o que
// precisa, como em listar({ res, q }), sem se preocupar com a ordem dos argumentos.

const banco = require("./banco");
const desenhar = require("./desenho");
const { completar } = require("./regras");
const { filtrar } = require("./filtros");
const { enviar, json } = require("./web");

// Campos que todo carro precisa ter ao ser cadastrado.
const CAMPOS = ["marca", "modelo", "ano", "cor", "categoria", "motor", "potencia_cv", "combustivel", "cambio", "portas"];
// Campos que podem faltar. Sem eles, o carro continua válido (veja os padrões em regras.js).
const OPCIONAIS = ["zero_a_cem", "foto_url"];

// Procura o carro do endereço. Se não existir, JÁ RESPONDE 404 e devolve undefined.
// Quem chama só precisa conferir "se achou, continua": a resposta de erro já foi enviada.
function acharCarro({ res, param }) {
  const carro = banco.achar(param);
  if (!carro) json(res, 404, { erro: "Carro não encontrado" });
  return carro;
}

// Confere o JSON enviado no cadastro. Se faltar algum campo obrigatório, responde 400
// ("pedido ruim") dizendo quais faltam, e devolve null. Se estiver tudo certo, devolve os dados.
// Esta é a única verificação da API, de propósito: o mínimo para não guardar um carro
// quebrado, sem a burocracia de conferir o tipo e a faixa de cada campo.
function lerCorpo({ res, corpo }) {
  // filter fica só com os campos obrigatórios que o cliente não enviou.
  const faltam = CAMPOS.filter((k) => corpo[k] === undefined);
  if (faltam.length) {
    json(res, 400, { erro: `Faltam campos: ${faltam.join(", ")}` });
    return null;
  }
  // Monta o carro copiando SÓ os campos conhecidos (obrigatórios + opcionais) que vieram.
  // Isso ignora qualquer campo extra enviado. Por exemplo, ninguém consegue escolher o próprio
  // "id" ao cadastrar: quem decide o id é o banco.
  // ("k in corpo" confere se o campo existe no objeto enviado.)
  return Object.fromEntries([...CAMPOS, ...OPCIONAIS].filter((k) => k in corpo).map((k) => [k, corpo[k]]));
}

// GET /carros: lista os carros. Primeiro completa cada um (IPVA, década, imagem) e depois
// aplica os filtros, porque alguns filtros (década, paga_ipva) usam valores calculados.
function listar({ res, q }) {
  json(res, 200, filtrar(banco.todos().map(completar), q));
}

// GET /carros/45: mostra um carro.
function mostrar(ctx) {
  const carro = acharCarro(ctx);
  // Se não achou, acharCarro já respondeu 404, então aqui não fazemos mais nada.
  if (carro) json(ctx.res, 200, completar(carro));
}

// POST /carros: cadastra um carro. 201 significa "Created" (criado), o status certo para isso.
function criar(ctx) {
  const dados = lerCorpo(ctx);
  // Se faltou campo, lerCorpo já respondeu 400 e devolveu null: o "if" não faz nada.
  if (dados) json(ctx.res, 201, completar(banco.criar(dados)));
}

// PUT /carros/45: troca TODOS os dados do carro (por isso os campos obrigatórios são exigidos de novo).
function atualizar(ctx) {
  const antigo = acharCarro(ctx);
  // "antigo && lerCorpo(ctx)": se o carro não existe, o "&&" para ali e nem tenta ler o corpo.
  // Isso evita responder duas vezes (primeiro 404 e depois 400), o que daria erro no Node.
  const dados = antigo && lerCorpo(ctx);
  if (dados) json(ctx.res, 200, completar(banco.substituir(antigo, dados)));
}

// DELETE /carros/45: apaga o carro.
function remover(ctx) {
  const carro = acharCarro(ctx);
  if (!carro) return;
  banco.remover(carro);
  // 204 significa "No Content" (deu certo e não há nada a devolver): o status padrão para DELETE.
  ctx.res.writeHead(204).end();
}

// GET /carros/45/imagem: o desenho (SVG) do carro, usado quando ele não tem foto.
function imagem(ctx) {
  const carro = acharCarro(ctx);
  if (carro) enviar(ctx.res, 200, "image/svg+xml; charset=utf-8", desenhar(carro));
}

module.exports = { listar, mostrar, criar, atualizar, remover, imagem };
