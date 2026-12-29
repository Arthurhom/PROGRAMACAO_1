// =============================================================================
// server.js: o ponto de partida. É este arquivo que você executa (node server.js)
// =============================================================================
// Ele faz três coisas: cria o servidor, descobre qual rota atende cada pedido e liga
// o servidor numa porta. O trabalho de cada rota está nos outros arquivos.
//
// Por que usar só o módulo "http" que já vem no Node, em vez de uma biblioteca como o Express?
// Para o projeto não ter nenhuma dependência: não precisa de "npm install", não tem pasta
// node_modules e não há bibliotecas de terceiros para manter atualizadas. Em troca, escrevemos
// nós mesmos a tabela de rotas (rotas.js) e a leitura do JSON (web.js), que são pequenas.

const http = require("http");
const { PORTA } = require("./config");
const { json, lerJson } = require("./web");
const rotas = require("./rotas");

// createServer recebe uma função que roda A CADA pedido que chega. Ela recebe:
//   req = o pedido (método, endereço, cabeçalhos, corpo)
//   res = a resposta, que vamos preencher e enviar
// É "async" porque dentro usamos "await" para esperar a leitura do corpo do pedido.
const servidor = http.createServer(async (req, res) => {
  // O try/catch evita que um erro inesperado derrube o servidor inteiro: se algo der errado
  // em qualquer rota, cai no "catch" abaixo e o cliente recebe um erro 500 (o servidor continua de pé).
  try {
    // req.url traz só o pedaço do endereço (ex.: "/carros?marca=fiat"). O construtor URL precisa
    // de um endereço completo para funcionar, então damos uma base qualquer ("http://localhost");
    // ela é só para completar e não afeta nada. Com isso temos url.pathname ("/carros") e
    // url.searchParams (os filtros) já separados.
    const url = new URL(req.url, "http://localhost");

    // Procura na tabela a PRIMEIRA rota cujo método é igual ao do pedido E cujo padrão combina
    // com o endereço. Cada item da tabela é uma lista [método, padrão, função]; a notação
    // "([metodo, padrao])" já separa os dois primeiros itens em variáveis.
    const rota = rotas.find(([metodo, padrao]) => metodo === req.method && padrao.test(url.pathname));
    // Nenhuma combinou: o endereço não existe, então responde 404. O "return" encerra aqui.
    if (!rota) return json(res, 404, { erro: "Rota não encontrada" });

    // Separa os itens da rota. A vírgula vazia no começo "pula" o método, que já não precisamos.
    const [, padrao, tratar] = rota;
    // Chama a função da rota passando o "ctx" (contexto) que ela espera:
    await tratar({
      res,
      // Transforma os filtros da URL num objeto simples: ?marca=fiat&ano=2023 vira { marca: "fiat", ano: "2023" }.
      q: Object.fromEntries(url.searchParams),
      // match devolve o que o padrão encontrou; o item [1] é o que estava entre parênteses
      // (o 45 em /carros/45). Em rotas sem parênteses, fica undefined, e tudo bem.
      param: url.pathname.match(padrao)[1],
      // O JSON do corpo (só tem conteúdo em POST e PUT; nos outros métodos vem {}).
      corpo: await lerJson(req),
    });
  } catch (erro) {
    // console.error mostra o problema no terminal para você investigar.
    console.error(erro);
    json(res, 500, { erro: "Erro interno" });
  }
});

// listen liga o servidor na porta e fica esperando pedidos. A função é chamada quando
// ele já está pronto, e só imprime o endereço no terminal.
servidor.listen(PORTA, () => console.log(`API de Carros em http://127.0.0.1:${PORTA}`));
