// =============================================================================
// banco.js: onde os carros ficam guardados
// =============================================================================
// Isto é um "banco de dados" bem simples: uma lista na memória do programa, que começa
// com o conteúdo do carros.json. Por isso o que você cadastra, edita ou apaga pela API
// some quando o servidor reinicia (o carros.json em si nunca é alterado).
//
// Por que um arquivo só para isso? Porque as rotas não precisam saber COMO os carros são
// guardados. Se um dia você quiser usar um banco de verdade (SQLite, por exemplo), só este
// arquivo muda; as rotas continuam chamando banco.achar(), banco.criar() e assim por diante.

// require de um .json já lê e converte o arquivo para uma lista de objetos JavaScript.
// Usamos "let" (e não "const") porque, ao editar ou apagar, trocamos a lista por uma nova.
let carros = require("./carros.json");

module.exports = {
  // Devolve a lista atual. É uma FUNÇÃO (e não a lista direto) de propósito: como a variável
  // "carros" é trocada por uma nova a cada edição, uma função sempre devolve a versão mais recente.
  todos: () => carros,

  // Procura um carro pelo id. O id chega da URL como TEXTO ("45"), mas no carros.json é
  // NÚMERO (45); o === não considera iguais um texto e um número, então convertemos com Number().
  // Se não achar, find devolve undefined, e as rotas respondem 404.
  achar: (id) => carros.find((c) => c.id === Number(id)),

  // Cadastra um carro novo e o devolve.
  criar(dados) {
    // O id novo é "o maior id existente + 1". Não usamos "quantidade de carros + 1" porque,
    // depois de apagar um carro, esse cálculo repetiria um id que já existiu, e a foto
    // do carro antigo (fotos/<id>.jpg) passaria a aparecer no carro novo.
    // O 0 em Math.max(0, ...) evita erro quando a lista está vazia.
    // Os "..." espalham os ids como argumentos separados: Math.max(1, 2, 3).
    const carro = { id: Math.max(0, ...carros.map((c) => c.id)) + 1, ...dados };
    carros.push(carro);
    return carro;
  },

  // Troca os dados de um carro por completo (é o que o PUT faz), mantendo o mesmo id.
  substituir(antigo, dados) {
    const carro = { id: antigo.id, ...dados };
    // map cria uma lista nova igual à antiga, trocando só o carro "antigo" pelo novo.
    // Comparamos com === entre os próprios objetos, o que identifica exatamente aquele carro.
    carros = carros.map((c) => (c === antigo ? carro : c));
    return carro;
  },

  // Apaga um carro: filter cria uma lista nova com todos, menos esse.
  remover(carro) {
    carros = carros.filter((c) => c !== carro);
  },
};
