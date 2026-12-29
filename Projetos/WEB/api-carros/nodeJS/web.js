// =============================================================================
// web.js: ferramentas para ler o pedido e montar a resposta HTTP
// =============================================================================
// Toda rota precisa fazer as mesmas coisas: responder com um status e um tipo de
// conteúdo, e ler o JSON que o cliente enviou. Em vez de repetir esse código em cada
// rota, ele fica aqui, escrito uma vez só e com nomes fáceis de entender.

// Envia uma resposta completa.
//   res      = o objeto de resposta do Node (é por ele que "falamos" com o navegador)
//   status   = o código HTTP: 200 (ok), 201 (criado), 400 (pedido ruim), 404 (não achei)...
//   tipo     = o Content-Type: avisa o navegador o que está chegando (JSON, imagem, página).
//              Sem isso ele não saberia se deve mostrar uma imagem ou um texto.
//   conteudo = o que vai no corpo da resposta (texto ou bytes)
function enviar(res, status, tipo, conteudo) {
  // writeHead escreve a "capa" da resposta: o status e os cabeçalhos.
  res.writeHead(status, { "Content-Type": tipo });
  // end envia o conteúdo e encerra a resposta. Sem o end, o navegador ficaria esperando para sempre.
  res.end(conteudo);
}

// Atalho para responder JSON, o formato de dados mais usado em APIs.
// JSON.stringify transforma um objeto JavaScript em texto JSON.
// "charset=utf-8" garante que os acentos (ã, é, ç) cheguem certos.
const json = (res, status, dados) => enviar(res, status, "application/json; charset=utf-8", JSON.stringify(dados));

// Lê o corpo do pedido (o que vem em POST e PUT) e o converte de texto JSON para objeto.
// Se estiver vazio ou inválido, devolve {} em vez de dar erro: aí a rota percebe que faltam
// campos e responde 400 com uma mensagem clara, que é mais amigável do que travar.
function lerJson(req) {
  // O corpo do pedido não chega de uma vez: chega em pedaços, aos poucos. Por isso
  // devolvemos uma Promise, que permite quem chamou usar "await" e esperar o fim da leitura.
  return new Promise((resolve) => {
    let texto = "";
    // Pede ao Node que entregue cada pedaço já como texto UTF-8. Sem isso, uma letra com
    // acento poderia ser cortada ao meio entre dois pedaços e sair errada.
    req.setEncoding("utf8");
    // "data" acontece a cada pedaço recebido: vamos juntando tudo em "texto".
    req.on("data", (pedaco) => (texto += pedaco));
    // "end" acontece quando não há mais nada a receber: aí dá para interpretar o JSON.
    req.on("end", () => {
      try {
        // "?? {}" cobre o caso do corpo ser a palavra "null", que o JSON.parse aceita
        // e devolve null; sem isso, o código das rotas tentaria ler campos de null e quebraria.
        resolve(JSON.parse(texto) ?? {});
      } catch {
        // JSON.parse dá erro se o texto estiver vazio ou mal formado (ex.: "{").
        resolve({});
      }
    });
  });
}

module.exports = { enviar, json, lerJson };
