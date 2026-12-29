// =============================================================================
// rotas.js: a tabela de rotas, ou seja, qual endereço chama qual função
// =============================================================================
// Cada linha é: [método HTTP, padrão do endereço, função que trata]. Ter tudo numa tabela
// deixa fácil enxergar de uma vez quais endereços a API tem; para criar uma rota nova,
// basta acrescentar uma linha (e a função correspondente).
//
// Como ler os padrões (chamados de "expressões regulares"):
//   ^ e $    marcam o começo e o fim: o endereço inteiro precisa combinar, não só um pedaço
//   \/       é uma barra "/" (a barra precisa de \ na frente porque delimita o padrão)
//   (\d+)    "\d+" quer dizer "um ou mais dígitos (0 a 9)"; os parênteses fazem o que foi
//            encontrado chegar à função como "param". Por isso /carros/45 funciona,
//            enquanto /carros/abc cai em "Rota não encontrada" (404) sem código extra.
//   \.       é um ponto de verdade (sem a barra, o ponto significaria "qualquer caractere")
// O método (GET, POST, PUT, DELETE) também conta: o mesmo endereço /carros/45 faz coisas
// diferentes conforme o método.

const carros = require("./rotas_carros");
const { pagina, foto } = require("./rotas_arquivos");

module.exports = [
  ["GET", /^\/$/, pagina], // a página inicial
  // Só aceita nomes como 12.jpg. Essa restrição é o que protege a pasta do projeto
  // (veja o comentário de segurança em rotas_arquivos.js).
  ["GET", /^\/fotos\/(\d+\.jpg)$/, foto],
  ["GET", /^\/carros$/, carros.listar], // lista (aceita filtros)
  ["POST", /^\/carros$/, carros.criar], // cadastra
  ["GET", /^\/carros\/(\d+)$/, carros.mostrar], // mostra um
  ["PUT", /^\/carros\/(\d+)$/, carros.atualizar], // troca os dados de um
  ["DELETE", /^\/carros\/(\d+)$/, carros.remover], // apaga um
  ["GET", /^\/carros\/(\d+)\/imagem$/, carros.imagem], // desenho SVG de um
];
