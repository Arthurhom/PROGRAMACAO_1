// =============================================================================
// rotas_arquivos.js: rotas que entregam arquivos (a página inicial e as fotos)
// =============================================================================
// O servidor não entrega "qualquer arquivo da pasta" automaticamente. Só entrega o que
// está aqui, de propósito: assim ninguém consegue pedir o server.js ou o carros.json
// pelo navegador.

const fs = require("fs");
const path = require("path");
const { FOTOS } = require("./config");
const { enviar, json } = require("./web");

// GET /: entrega a página index.html.
// readFile LÊ o arquivo sem travar o servidor: enquanto o disco trabalha, o Node pode atender
// outros pedidos, e quando termina chama a função que passamos (o "callback") com o resultado.
// O parâmetro "erro" não é usado aqui porque index.html faz parte do projeto e sempre existe.
function pagina({ res }) {
  fs.readFile(path.join(__dirname, "index.html"), (erro, html) => enviar(res, 200, "text/html; charset=utf-8", html));
}

// GET /fotos/12.jpg: entrega uma foto.
// SEGURANÇA: "param" é o que veio da URL, e juntá-lo ao caminho da pasta poderia deixar alguém
// pedir /fotos/../server.js e ler arquivos fora da pasta. O que impede isso é a tabela de rotas
// (rotas.js), que só deixa chegar aqui nomes no formato "números.jpg", sem barras nem "..".
function foto({ res, param }) {
  fs.readFile(path.join(FOTOS, param), (erro, bytes) =>
    // Se houve erro (normalmente: o carro ainda não tem foto baixada), responde 404.
    erro ? json(res, 404, { erro: "Foto não encontrada" }) : enviar(res, 200, "image/jpeg", bytes)
  );
}

module.exports = { pagina, foto };
