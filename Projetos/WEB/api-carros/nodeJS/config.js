// =============================================================================
// config.js: as configurações do projeto num lugar só
// =============================================================================
// Por que este arquivo existe? Para que os valores que podem mudar (porta, pasta das
// fotos, ano do IPVA) fiquem juntos e com nome. Quando precisar mudar um deles, você
// edita um único arquivo, em vez de procurar números "soltos" espalhados pelo código.

// "path" é um módulo que já vem com o Node. Ele monta caminhos de arquivo corretos
// para cada sistema (o Windows usa \ e o Mac/Linux usam /) sem você se preocupar com isso.
const path = require("path");

// module.exports define o que este arquivo "entrega" para quem fizer require("./config").
module.exports = {
  // Porta do servidor: é o número depois dos dois pontos em http://127.0.0.1:8000.
  // process.env.PORT lê a variável de ambiente PORT, caso você tenha definido uma
  // (no Windows: set PORT=3000). O "||" significa "ou": sem PORT, usa 8000.
  // Assim dá para trocar a porta sem mexer no código, o que ajuda quando a 8000 está ocupada.
  PORTA: process.env.PORT || 8000,

  // Pasta das fotos. __dirname é o caminho da pasta onde este arquivo está. Usamos ele
  // (e não "./fotos") porque um caminho relativo depende da pasta em que o terminal estava
  // quando você rodou "node"; já o __dirname sempre aponta para a pasta do projeto.
  FOTOS: path.join(__dirname, "fotos"),

  // Ano usado para calcular o IPVA (veja regras.js). Fica aqui porque muda a cada ano.
  ANO_IPVA: 2027,
};
