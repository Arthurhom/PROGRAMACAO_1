// =============================================================================
// desenho.js: o desenho do carro, usado quando ele não tem foto
// =============================================================================
// O desenho é um SVG: uma imagem escrita em TEXTO, feita de formas (retângulos, círculos,
// contornos). Por que SVG em vez de PNG ou JPG? Porque pode ser gerado por código, na hora,
// com a cor e o nome de cada carro, sem precisar guardar uma imagem para cada um. E ele
// fica nítido em qualquer tamanho de tela.

// Cor do desenho para cada cor de carro. A chave é o nome em minúsculas, o valor é o código
// de cor da web (#RRGGBB, em hexadecimal: vermelho, verde e azul).
const CORES = {
  vermelho: "#c62828", branco: "#f5f5f5", prata: "#b0bec5", azul: "#1565c0", preto: "#212121",
  cinza: "#6d6d6d", laranja: "#ef6c00", amarelo: "#fdd835", verde: "#2e7d32",
};

// Contorno da carroceria de cada categoria. Cada texto é uma sequência de comandos de desenho
// do SVG, como se fosse "mova a caneta e trace linhas":
//   M x y  = mover a caneta para o ponto (x, y) sem desenhar
//   L x y  = traçar uma linha reta até (x, y)
//   H x    = traçar uma linha horizontal até a posição x
//   V y    = traçar uma linha vertical até a posição y
//   Z      = fechar a forma, voltando ao ponto de partida
// A tela do desenho tem 320 de largura por 200 de altura; o chão do carro fica em y = 130.
// Cada categoria tem um perfil diferente: o SUV é mais alto, o esportivo é baixo, o utilitário
// é uma caixa (perua/van), e assim por diante.
const FORMAS = {
  hatch: "M30 130V100L80 90L120 50H250L285 95V130Z",
  "sedã": "M20 130V100L85 90L130 55H230L275 92L300 98V130Z",
  suv: "M30 130V85L80 75L115 35H265L290 75V130Z",
  picape: "M20 130V95L70 85L105 45H180L195 90H300V130Z",
  esportivo: "M25 130V108L90 96L135 68H215L265 98L305 106V130Z",
  "utilitário": "M30 130V50H270L300 90V130Z",
};

// SEGURANÇA: o nome do carro vem do cadastro, ou seja, de quem usa a API, e vai ser escrito
// dentro do SVG. Se alguém cadastrasse um modelo como "<script>...</script>", esse código
// poderia rodar no navegador de quem abrisse a imagem. Por isso, antes de escrever o nome,
// trocamos os caracteres especiais (& < > " ') pelo seu código numérico (como &#60; para "<"),
// que o navegador mostra como texto comum e nunca executa.
//   /[&<>"']/g   = "qualquer um destes caracteres, em todo o texto" (o g quer dizer "global")
//   c.charCodeAt(0) = o número do caractere na tabela de caracteres
const escapar = (s) => String(s).replace(/[&<>"']/g, (c) => `&#${c.charCodeAt(0)};`);

// Recebe um carro e devolve o texto do SVG.
module.exports = function desenhar(carro) {
  // Cor do carro: procura o nome da cor na tabela. Se não achar (uma cor que não está na lista),
  // o "||" usa um cinza neutro, para o desenho nunca ficar sem cor.
  // String(...).toLowerCase() deixa "Azul" e "azul" iguais e evita erro com valores estranhos.
  const cor = CORES[String(carro.cor).toLowerCase()] || "#8e8e8e";

  // Mesma ideia para a forma: categoria desconhecida usa o formato de hatch.
  const forma = FORMAS[String(carro.categoria).toLowerCase()] || FORMAS.hatch;

  // As rodas: dois conjuntos de círculos (pneu escuro e calota clara), um em x = 85 e outro
  // em x = 240. Usamos map para repetir o mesmo desenho em cada posição, em vez de escrever
  // o código duas vezes; join("") junta os dois textos num só. "cx e cy" são o centro do
  // círculo e "r" é o raio.
  const rodas = [85, 240]
    .map((x) => `<circle cx="${x}" cy="130" r="23" fill="#111"/><circle cx="${x}" cy="130" r="10" fill="#ccc"/>`)
    .join("");

  // O texto que aparece no rodapé do desenho, já protegido pela função escapar.
  const nome = escapar(`${carro.marca} ${carro.modelo} ${carro.ano}`);

  // Monta o SVG juntando as partes, de trás para frente (o que vem depois fica por cima):
  //   1) a tag <svg> com o tamanho da tela (viewBox) e o fundo azul claro (rect)
  //   2) a carroceria (path), com a cor do carro e uma borda cinza escura
  //   3) as rodas
  //   4) o nome, centralizado (text-anchor="middle") no meio da largura (x = 160)
  return (
    '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 320 200">' +
    '<rect width="320" height="200" fill="#e3f2fd"/>' +
    `<path d="${forma}" fill="${cor}" stroke="#333" stroke-width="3"/>${rodas}` +
    `<text x="160" y="185" text-anchor="middle" font-family="sans-serif" font-size="16">${nome}</text></svg>`
  );
};
