// =============================================================================
// regras.js: o que a API calcula na hora, em vez de guardar no carros.json
// =============================================================================
// Década, IPVA e qual imagem mostrar são DERIVADOS de outros dados. Guardá-los no
// carros.json seria arriscado: se você mudasse o ano de um carro e esquecesse de mudar
// a década, os dados ficariam contraditórios. Calculando na hora, isso nunca acontece.

// "fs" (file system) é o módulo do Node para ler e verificar arquivos.
const fs = require("fs");
const path = require("path");
const { FOTOS, ANO_IPVA } = require("./config");

// ----- IPVA ------------------------------------------------------------------
// Regra de Minas Gerais: carro com 20 anos ou mais de fabricação é isento (EC 137/2025).
// Elétricos e híbridos pagam, a não ser os novos fabricados em Minas. Cada estado tem suas
// regras, por isso a conta está numa função separada e fácil de trocar.
// Devolve dois valores: se paga (true/false) e o motivo em texto, que a página mostra.
function ipva(c) {
  // Idade na data do IPVA. Ex.: um carro de 1974 em 2027 tem 53 anos.
  const idade = ANO_IPVA - c.ano;

  // Primeira regra: 20 anos ou mais = isento. O return encerra a função aqui,
  // então as regras abaixo só valem para carros com menos de 20 anos.
  if (idade >= 20) return { paga_ipva: false, ipva_motivo: `Isento: ${idade} anos de fabricação (20 anos ou mais)` };

  // Para decidir se é elétrico ou híbrido, comparamos o combustível em minúsculas.
  // String(...) garante que não quebre se alguém cadastrar um valor que não seja texto,
  // e toLowerCase() faz "Elétrico", "elétrico" e "ELÉTRICO" serem tratados do mesmo jeito.
  const verde = ["elétrico", "híbrido"].includes(String(c.combustivel).toLowerCase());
  return {
    paga_ipva: true,
    // Operador "? :" = "se for verde, este texto; senão, este outro".
    ipva_motivo: verde
      ? "Paga: em MG, elétricos e híbridos só são isentos se novos e fabricados em Minas"
      : "Paga IPVA (menos de 20 anos de fabricação)",
  };
}

// ----- Créditos das fotos --------------------------------------------------------
// O baixar_fotos.js grava em fotos/creditos.json quem tirou cada foto e qual a licença
// (as fotos da Wikimedia exigem esse crédito). Esta função lê esse arquivo.
function lerCreditos() {
  try {
    return JSON.parse(fs.readFileSync(path.join(FOTOS, "creditos.json"), "utf-8"));
  } catch {
    // Se o arquivo não existe (você ainda não baixou fotos), não é erro:
    // simplesmente não há créditos. Por isso devolvemos um objeto vazio.
    return {};
  }
}

// ----- Montagem do carro que vai para o cliente ---------------------------------
// Pega o carro como está guardado e acrescenta o que é calculado na hora.
function completar(c) {
  // O carro tem foto real se NÃO tem foto_url cadastrada e existe o arquivo fotos/<id>.jpg.
  // existsSync é a versão que "espera" a resposta; aqui não tem problema, porque é uma
  // verificação rapidíssima num arquivo local.
  const temFoto = !c.foto_url && fs.existsSync(path.join(FOTOS, `${c.id}.jpg`));

  return {
    // Valores padrão: todo carro sai da API com estes dois campos, mesmo sem tê-los no JSON.
    // Eles vêm ANTES do "...c" de propósito: se o carro tiver um valor próprio, o dele vence.
    zero_a_cem: null,
    foto_url: null,
    // "...c" copia todos os campos do carro para este objeto novo (o original não é alterado).
    ...c,
    // Década: 1974 / 10 = 197,4; Math.floor arredonda para baixo (197); vezes 10 = 1970.
    decada: Math.floor(c.ano / 10) * 10,
    // Acrescenta paga_ipva e ipva_motivo (o resultado da função ipva).
    ...ipva(c),
    // Qual imagem usar, em ordem de prioridade:
    //   1) a foto_url que você cadastrou   2) a foto baixada em fotos/<id>.jpg   3) o desenho SVG
    imagem_url: c.foto_url || (temFoto ? `/fotos/${c.id}.jpg` : `/carros/${c.id}/imagem`),
    // O crédito só faz sentido para fotos baixadas. "?? null" troca "não encontrado" (undefined) por null.
    foto_credito: temFoto ? lerCreditos()[c.id] ?? null : null,
  };
}

module.exports = { completar };
