// =============================================================================
// filtros.js: os filtros de GET /carros (ex.: /carros?marca=fiat&decada=1970)
// =============================================================================
// Está num arquivo próprio para que a rota de listar fique curta e para que, ao criar
// um filtro novo, você saiba exatamente onde mexer.

// Compara dois valores ignorando maiúsculas e minúsculas, para que "fiat", "Fiat" e "FIAT"
// funcionem igual. String(...) evita erro caso algum valor não seja texto.
const igual = (a, b) => String(a).toLowerCase() === String(b).toLowerCase();

// Recebe a lista de carros e os filtros pedidos na URL (q), e devolve só os carros que passam.
// Todos os valores de q chegam como TEXTO, mesmo que sejam números: por isso o Number() abaixo.
function filtrar(carros, q) {
  return carros.filter(
    (c) =>
      // O padrão de cada linha é: "se o filtro não foi pedido, deixa passar; se foi, confere".
      // "!q.marca" é verdadeiro quando o filtro está ausente (ou vazio). O "||" então
      // para ali e a condição conta como cumprida. O "&&" exige que TODAS as linhas sejam
      // verdadeiras, ou seja, os filtros se somam: marca=fiat E decada=1970.
      (!q.marca || igual(c.marca, q.marca)) &&
      (!q.categoria || igual(c.categoria, q.categoria)) &&
      (!q.combustivel || igual(c.combustivel, q.combustivel)) &&
      // Se alguém mandar ?ano=abc, Number("abc") vira NaN (não é número) e nenhum carro
      // é igual a NaN: a lista volta vazia, sem causar erro.
      (!q.ano || c.ano === Number(q.ano)) &&
      (!q.decada || c.decada === Number(q.decada)) &&
      // paga_ipva chega como o texto "true" ou "false"; transformamos o valor do carro
      // em texto para comparar do mesmo jeito.
      (!q.paga_ipva || String(c.paga_ipva) === q.paga_ipva) &&
      // Carros sem o tempo de 0 a 100 (null) ficam de fora: não dá para dizer que são rápidos.
      (!q.zero_a_cem_max || (c.zero_a_cem !== null && c.zero_a_cem <= Number(q.zero_a_cem_max)))
  );
}

module.exports = { filtrar };
