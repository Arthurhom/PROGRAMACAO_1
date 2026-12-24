/**
 * API de Carros (Node.js + Express)
 *
 * Instalar:  npm install
 * Rodar:     npm start
 */
const fs = require("fs");
const path = require("path");
const express = require("express");

const app = express();
app.use(express.json());

// "Banco de dados" em memória: os dados se perdem ao reiniciar o servidor
// Colunas: marca, modelo, ano, cor, categoria, motor, potencia_cv, combustivel, cambio, portas, quilometragem, zero_a_cem (segundos, null se desconhecido)
const SEMENTE = [
  ["Fiat", "Argo", 2023, "Vermelho", "Hatch", "1.0", 75, "Flex", "Manual", 4, 18000, 13.5],
  ["Volkswagen", "Polo", 2024, "Branco", "Hatch", "1.0 Turbo", 116, "Flex", "Automático", 4, 9000, 10.0],
  ["Chevrolet", "Onix", 2022, "Prata", "Hatch", "1.0", 82, "Flex", "Manual", 4, 31000, 12.5],
  ["Hyundai", "HB20", 2023, "Azul", "Hatch", "1.0", 80, "Flex", "Manual", 4, 22000, 13.2],
  ["Toyota", "Corolla", 2024, "Preto", "Sedã", "2.0", 175, "Flex", "Automático", 4, 12000, 9.6],
  ["Honda", "Civic", 2021, "Cinza", "Sedã", "2.0", 155, "Flex", "Automático", 4, 45000, 9.9],
  ["Jeep", "Compass", 2023, "Branco", "SUV", "1.3 Turbo", 185, "Flex", "Automático", 4, 27000, 9.0],
  ["Volkswagen", "T-Cross", 2024, "Cinza", "SUV", "1.0 Turbo", 128, "Flex", "Automático", 4, 8000, 10.4],
  ["Hyundai", "Creta", 2022, "Prata", "SUV", "1.0 Turbo", 120, "Flex", "Automático", 4, 36000, 10.8],
  ["Fiat", "Toro", 2023, "Vermelho", "Picape", "1.3 Turbo", 185, "Flex", "Automático", 4, 29000, 9.1],
  ["Toyota", "Hilux", 2022, "Preto", "Picape", "2.8", 204, "Diesel", "Automático", 4, 52000, 10.5],
  ["BYD", "Dolphin", 2024, "Azul", "Hatch", "Elétrico", 95, "Elétrico", "Automático", 4, 6000, 12.3],
  ["Dodge", "Charger R/T", 1971, "Verde", "Esportivo", "5.2 V8", 215, "Gasolina", "Manual", 2, 64000, 9.8],
  ["Volkswagen", "SP2", 1973, "Laranja", "Esportivo", "1.7", 75, "Gasolina", "Manual", 2, 41000, 15.5],
  ["Volkswagen", "Fusca 1300", 1974, "Azul", "Sedã", "1.3", 46, "Gasolina", "Manual", 2, 98000, 34.0],
  ["Ford", "Maverick GT", 1974, "Laranja", "Esportivo", "5.0 V8", 199, "Gasolina", "Manual", 2, 72000, 9.8],
  ["Volkswagen", "Brasília", 1976, "Amarelo", "Hatch", "1.6", 65, "Gasolina", "Manual", 2, 115000, 21.0],
  ["Chevrolet", "Opala SS", 1976, "Vermelho", "Esportivo", "4.1", 148, "Gasolina", "Manual", 2, 88000, 11.2],
  ["Volkswagen", "Golf GTI", 1976, "Branco", "Hatch", "1.6", 110, "Gasolina", "Manual", 3, 120000, 9.0],
  ["Citroën", "2CV", 1975, "Amarelo", "Hatch", "0.6", 29, "Gasolina", "Manual", 4, 57000, null],
  ["Audi", "Quattro", 1982, "Branco", "Esportivo", "2.1 Turbo", 200, "Gasolina", "Manual", 2, 95000, 7.1],
  ["Ford", "Escort XR3", 1984, "Branco", "Hatch", "1.6", 83, "Gasolina", "Manual", 2, 134000, 12.5],
  ["Mercedes-Benz", "190E 2.3-16", 1986, "Cinza", "Sedã", "2.3", 185, "Gasolina", "Manual", 4, 142000, 7.5],
  ["Porsche", "911 Carrera 3.2", 1986, "Vermelho", "Esportivo", "3.2", 231, "Gasolina", "Manual", 2, 78000, 5.6],
  ["Peugeot", "205 GTI", 1988, "Vermelho", "Hatch", "1.9", 130, "Gasolina", "Manual", 3, 110000, 7.8],
  ["BMW", "M3 E30", 1988, "Preto", "Esportivo", "2.3", 200, "Gasolina", "Manual", 2, 89000, 6.7],
  ["Volkswagen", "Gol GTI", 1989, "Preto", "Hatch", "2.0", 120, "Gasolina", "Manual", 2, 126000, 8.9],
  ["Fiat", "Uno Mille", 1990, "Branco", "Hatch", "1.0", 48, "Gasolina", "Manual", 2, 170000, 22.0],
  ["Honda", "NSX", 1991, "Vermelho", "Esportivo", "3.0 V6", 274, "Gasolina", "Manual", 2, 52000, 5.5],
  ["Chevrolet", "Monza", 1991, "Prata", "Sedã", "2.0", 116, "Gasolina", "Manual", 4, 155000, 10.5],
  ["Gurgel", "BR-800", 1991, "Branco", "Hatch", "0.8", 30, "Gasolina", "Manual", 2, 48000, null],
  ["Chevrolet", "Vectra GSi", 1994, "Cinza", "Sedã", "2.0", 150, "Gasolina", "Manual", 4, 138000, 8.8],
  ["Fiat", "Tempra Turbo", 1994, "Prata", "Sedã", "2.0 Turbo", 165, "Gasolina", "Manual", 4, 121000, 8.3],
  ["Fiat", "Uno Turbo", 1994, "Preto", "Hatch", "1.4 Turbo", 118, "Gasolina", "Manual", 2, 99000, 7.8],
  ["Chevrolet", "Corsa GSi", 1995, "Vermelho", "Hatch", "1.6", 106, "Gasolina", "Manual", 2, 112000, 10.1],
  ["Honda", "Civic Type R (EK9)", 1997, "Branco", "Hatch", "1.6", 185, "Gasolina", "Manual", 3, 84000, 6.8],
  ["Toyota", "Corolla Levin (AE86)", 1985, "Branco", "Esportivo", "1.6", 128, "Gasolina", "Manual", 2, 130000, 8.2],
  ["Nissan", "Skyline GT-R (R34)", 1999, "Azul", "Esportivo", "2.6 Turbo", 280, "Gasolina", "Manual", 2, 67000, 5.0],
  ["Mitsubishi", "Lancer Evolution VI", 1999, "Branco", "Esportivo", "2.0 Turbo", 280, "Gasolina", "Manual", 4, 73000, 4.7],
  ["Toyota", "Corolla", 2005, "Prata", "Sedã", "1.8", 136, "Gasolina", "Automático", 4, 148000, 10.8],
  ["Honda", "Civic", 2007, "Preto", "Sedã", "1.8", 140, "Flex", "Manual", 4, 162000, 9.7],
  ["Volkswagen", "Gol G4", 2007, "Branco", "Hatch", "1.0", 76, "Flex", "Manual", 4, 175000, 13.5],
  ["Chevrolet", "Celta", 2008, "Prata", "Hatch", "1.0", 78, "Flex", "Manual", 2, 140000, 12.9],
  ["Volkswagen", "Kombi", 2013, "Branco", "Utilitário", "1.4", 80, "Flex", "Manual", 3, 60000, 20.0],
  ["Renault", "Sandero RS", 2014, "Preto", "Hatch", "2.0", 145, "Flex", "Manual", 4, 76000, 8.5],
  ["Honda", "Fit", 2015, "Cinza", "Hatch", "1.5", 116, "Flex", "Automático", 4, 68000, 10.8],
  ["Ford", "Ka", 2018, "Prata", "Hatch", "1.0", 85, "Flex", "Manual", 4, 52000, 11.8],
  ["Mitsubishi", "L200 Triton Sport", 2024, "Preto", "Picape", "2.4", 190, "Diesel", "Automático", 4, 15000, 11.2],
  ["Ford", "Mustang Mach 1", 2022, "Amarelo", "Esportivo", "5.0 V8", 480, "Gasolina", "Automático", 2, 11000, 4.4],
  ["Ford", "Ranger Raptor", 2023, "Cinza", "Picape", "3.0 V6 Turbo", 292, "Gasolina", "Automático", 4, 12000, 7.9],
  ["Chevrolet", "Tracker", 2024, "Branco", "SUV", "1.2 Turbo", 133, "Flex", "Automático", 4, 7000, 9.9],
  ["Chevrolet", "S10 High Country", 2024, "Preto", "Picape", "2.8", 200, "Diesel", "Automático", 4, 9000, 10.3],
  ["Volkswagen", "Amarok V6", 2024, "Cinza", "Picape", "3.0 V6", 258, "Diesel", "Automático", 4, 10000, 7.9],
  ["Volkswagen", "Golf GTI", 2024, "Vermelho", "Hatch", "2.0 Turbo", 245, "Gasolina", "Automático", 4, 5000, 6.3],
  ["Fiat", "Pulse Abarth", 2024, "Vermelho", "SUV", "1.3 Turbo", 185, "Flex", "Automático", 4, 6000, 7.2],
  ["Fiat", "Strada Volcano", 2024, "Branco", "Picape", "1.3", 99, "Flex", "Automático", 4, 8000, 12.5],
  ["Fiat", "Cronos", 2024, "Prata", "Sedã", "1.3", 107, "Flex", "Manual", 4, 13000, 11.0],
  ["Honda", "HR-V", 2024, "Cinza", "SUV", "1.5 Turbo", 177, "Gasolina", "Automático", 4, 9000, 8.9],
  ["Honda", "Civic Type R", 2024, "Branco", "Hatch", "2.0 Turbo", 330, "Gasolina", "Manual", 4, 3000, 5.4],
  ["Toyota", "Corolla Cross Hybrid", 2024, "Prata", "SUV", "1.8 Híbrido", 122, "Híbrido", "Automático", 4, 10000, 11.2],
  ["Toyota", "Yaris", 2024, "Vermelho", "Hatch", "1.5", 105, "Flex", "Automático", 4, 11000, 12.0],
  ["Jeep", "Wrangler Rubicon", 2024, "Verde", "SUV", "2.0 Turbo", 272, "Gasolina", "Automático", 4, 8000, 7.0],
  ["Kia", "Stonic", 2024, "Branco", "SUV", "1.0 Turbo", 120, "Flex", "Automático", 4, 12000, 10.5],
  ["Nissan", "Kicks", 2024, "Vermelho", "SUV", "1.6", 114, "Flex", "Automático", 4, 14000, 11.9],
  ["Citroën", "C3", 2024, "Branco", "Hatch", "1.0", 77, "Flex", "Manual", 4, 16000, 13.3],
  ["BYD", "Dolphin Mini", 2024, "Verde", "Hatch", "Elétrico", 75, "Elétrico", "Automático", 4, 5000, 14.9],
  ["BYD", "Seal", 2024, "Azul", "Sedã", "Elétrico AWD", 530, "Elétrico", "Automático", 4, 7000, 3.8],
  ["GWM", "Haval H6 HEV2", 2024, "Preto", "SUV", "1.5 Turbo Híbrido", 243, "Híbrido", "Automático", 4, 9000, 8.2],
  ["GWM", "Ora 03", 2024, "Vermelho", "Hatch", "Elétrico", 171, "Elétrico", "Automático", 4, 6000, null],
  ["Mercedes-Benz", "AMG A 45 S", 2024, "Cinza", "Hatch", "2.0 Turbo", 421, "Gasolina", "Automático", 4, 4000, 3.9],
  ["Porsche", "911 GT3", 2023, "Branco", "Esportivo", "4.0", 510, "Gasolina", "Automático", 2, 3000, 3.4],
  ["Audi", "RS3 Sedan", 2023, "Cinza", "Sedã", "2.5 Turbo", 400, "Gasolina", "Automático", 4, 8000, 3.8],
];
const COLUNAS = ["marca", "modelo", "ano", "cor", "categoria", "motor", "potencia_cv", "combustivel", "cambio", "portas", "quilometragem", "zero_a_cem"];
const CAMPOS = COLUNAS.slice(0, -1);

const carros = new Map();
let proximoId = 1;

// ---------- IPVA (regra de Minas Gerais) ----------
// Imunidade nacional (EC 137/2025): passeio, caminhonete e misto com 20 anos ou mais de fabricação.
// Em MG, elétricos e híbridos só são isentos se forem novos e fabricados no estado.
// O IPVA varia por estado: ajuste esta função se a sua regra for outra.
const ANO_IPVA = Number(process.env.ANO_IPVA) || 2027;

function ipva(c) {
  const idade = ANO_IPVA - c.ano;
  if (idade >= 20) {
    return { paga_ipva: false, ipva_motivo: `Isento: ${idade} anos de fabricação (20 anos ou mais)` };
  }
  if (["elétrico", "híbrido"].includes(c.combustivel.toLowerCase())) {
    return { paga_ipva: true, ipva_motivo: "Paga: em MG, elétricos e híbridos só são isentos se novos e fabricados em Minas" };
  }
  return { paga_ipva: true, ipva_motivo: "Paga IPVA (menos de 20 anos de fabricação)" };
}

function montar(id, d) {
  const c = { id };
  for (const k of CAMPOS) c[k] = d[k];
  c.zero_a_cem = d.zero_a_cem ?? null; // segundos de 0 a 100 km/h
  c.foto_url = d.foto_url ?? null;
  c.decada = Math.floor(c.ano / 10) * 10;
  return { ...c, ...ipva(c) };
}

for (const linha of SEMENTE) {
  const d = Object.fromEntries(COLUNAS.map((k, i) => [k, linha[i]]));
  carros.set(proximoId, montar(proximoId, d));
  proximoId++;
}

// ---------- fotos ----------
// Fotos reais ficam em fotos/<id>.jpg (veja baixar_fotos.js); sem foto, usa o desenho SVG.
const FOTOS = process.env.FOTOS_DIR || path.join(__dirname, "fotos");

function lerCreditos() {
  try {
    return JSON.parse(fs.readFileSync(path.join(FOTOS, "creditos.json"), "utf-8"));
  } catch {
    return {};
  }
}

function saida(c, creditos) {
  const local = fs.existsSync(path.join(FOTOS, `${c.id}.jpg`));
  const foto = c.foto_url || (local ? `/fotos/${c.id}.jpg` : null);
  return {
    ...c,
    imagem_url: foto || `/carros/${c.id}/imagem`,
    foto_credito: !c.foto_url && local ? creditos[c.id] ?? null : null,
  };
}

// ---------- validação ----------
const texto = (v) => typeof v === "string";
const naoVazio = (v) => typeof v === "string" && v.length > 0;
const inteiro = (min, max = Infinity) => (v) => Number.isInteger(v) && v >= min && v <= max;

const REGRAS = {
  marca: [naoVazio, "texto não vazio"],
  modelo: [naoVazio, "texto não vazio"],
  ano: [inteiro(1886, 2027), "inteiro de 1886 a 2027"],
  cor: [naoVazio, "texto não vazio"],
  categoria: [texto, "texto"],
  motor: [texto, "texto"],
  potencia_cv: [inteiro(1), "inteiro maior que 0"],
  combustivel: [texto, "texto"],
  cambio: [texto, "texto"],
  portas: [inteiro(2, 5), "inteiro de 2 a 5"],
  quilometragem: [inteiro(0), "inteiro maior ou igual a 0"],
};

function validar(corpo) {
  const erros = [];
  if (corpo === null || typeof corpo !== "object" || Array.isArray(corpo)) {
    return { erros: [{ campo: "corpo", erro: "envie um objeto JSON" }] };
  }
  for (const [campo, [ok, esperado]] of Object.entries(REGRAS)) {
    if (!(campo in corpo)) erros.push({ campo, erro: "campo obrigatório" });
    else if (!ok(corpo[campo])) erros.push({ campo, erro: `esperado ${esperado}` });
  }
  if (corpo.zero_a_cem != null && !(typeof corpo.zero_a_cem === "number" && corpo.zero_a_cem > 0)) {
    erros.push({ campo: "zero_a_cem", erro: "esperado número maior que 0 (segundos) ou null" });
  }
  if (corpo.foto_url != null && !texto(corpo.foto_url)) {
    erros.push({ campo: "foto_url", erro: "esperado texto ou null" });
  }
  return { erros, dados: corpo };
}

const erro422 = (res, detail) => res.status(422).json({ detail });

function idDaRota(req, res) {
  if (!/^\d+$/.test(req.params.id)) {
    erro422(res, [{ campo: "id", erro: "esperado inteiro" }]);
    return null;
  }
  const id = Number(req.params.id);
  if (!carros.has(id)) {
    res.status(404).json({ detail: "Carro não encontrado" });
    return null;
  }
  return id;
}

// ---------- rotas ----------
app.get("/carros", (req, res) => {
  const { marca, ano, categoria, combustivel, paga_ipva, decada, zero_a_cem_max } = req.query;
  const anoN = ano === undefined ? undefined : Number(ano);
  const decadaN = decada === undefined ? undefined : Number(decada);
  if (anoN !== undefined && !Number.isInteger(anoN)) return erro422(res, [{ campo: "ano", erro: "esperado inteiro" }]);
  if (decadaN !== undefined && !Number.isInteger(decadaN)) return erro422(res, [{ campo: "decada", erro: "esperado inteiro, como 1970" }]);
  const limiteN = zero_a_cem_max === undefined ? undefined : Number(zero_a_cem_max);
  if (limiteN !== undefined && !Number.isFinite(limiteN)) {
    return erro422(res, [{ campo: "zero_a_cem_max", erro: "esperado número (segundos)" }]);
  }
  if (paga_ipva !== undefined && !["true", "false"].includes(paga_ipva)) {
    return erro422(res, [{ campo: "paga_ipva", erro: "esperado true ou false" }]);
  }

  const igual = (a, b) => String(a).toLowerCase() === String(b).toLowerCase();
  const lista = [...carros.values()].filter(
    (c) =>
      (marca === undefined || igual(c.marca, marca)) &&
      (anoN === undefined || c.ano === anoN) &&
      (categoria === undefined || igual(c.categoria, categoria)) &&
      (combustivel === undefined || igual(c.combustivel, combustivel)) &&
      (decadaN === undefined || c.decada === decadaN) &&
      (limiteN === undefined || (c.zero_a_cem !== null && c.zero_a_cem <= limiteN)) &&
      (paga_ipva === undefined || c.paga_ipva === (paga_ipva === "true"))
  );
  const creditos = lerCreditos();
  res.json(lista.map((c) => saida(c, creditos)));
});

app.get("/carros/:id", (req, res) => {
  const id = idDaRota(req, res);
  if (id !== null) res.json(saida(carros.get(id), lerCreditos()));
});

app.post("/carros", (req, res) => {
  const { erros, dados } = validar(req.body);
  if (erros.length) return erro422(res, erros);
  const carro = montar(proximoId, dados);
  carros.set(carro.id, carro);
  proximoId++;
  res.status(201).json(saida(carro, lerCreditos()));
});

app.put("/carros/:id", (req, res) => {
  const id = idDaRota(req, res);
  if (id === null) return;
  const { erros, dados } = validar(req.body);
  if (erros.length) return erro422(res, erros);
  const carro = montar(id, dados);
  carros.set(id, carro);
  res.json(saida(carro, lerCreditos()));
});

app.delete("/carros/:id", (req, res) => {
  const id = idDaRota(req, res);
  if (id === null) return;
  carros.delete(id);
  res.status(204).end();
});

// ---------- imagem ilustrativa (SVG) ----------
const CORES = {
  vermelho: "#c62828", branco: "#f5f5f5", prata: "#b0bec5",
  azul: "#1565c0", preto: "#212121", cinza: "#6d6d6d",
  laranja: "#ef6c00", amarelo: "#fdd835", verde: "#2e7d32",
};
// Contorno da carroceria para cada categoria
const FORMAS = {
  hatch: "M30 130V100L80 90L120 50H250L285 95V130Z",
  "sedã": "M20 130V100L85 90L130 55H230L275 92L300 98V130Z",
  suv: "M30 130V85L80 75L115 35H265L290 75V130Z",
  picape: "M20 130V95L70 85L105 45H180L195 90H300V130Z",
  esportivo: "M25 130V108L90 96L135 68H215L265 98L305 106V130Z",
  "utilitário": "M30 130V50H270L300 90V130Z",
};
const escapar = (s) =>
  String(s).replace(/[&<>"']/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#x27;" }[c]));

app.get("/carros/:id/imagem", (req, res) => {
  const id = idDaRota(req, res);
  if (id === null) return;
  const c = carros.get(id);
  const cor = CORES[c.cor.toLowerCase()] || "#8e8e8e";
  const forma = FORMAS[c.categoria.toLowerCase()] || FORMAS.hatch;
  const rodas = [85, 240]
    .map((x) => `<circle cx="${x}" cy="130" r="23" fill="#111"/><circle cx="${x}" cy="130" r="10" fill="#ccc"/>`)
    .join("");
  const nome = escapar(`${c.marca} ${c.modelo} ${c.ano}`);
  const svg =
    '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 320 200">' +
    '<rect width="320" height="200" fill="#e3f2fd"/>' +
    `<path d="${forma}" fill="${cor}" stroke="#333" stroke-width="3"/>` +
    `${rodas}<text x="160" y="185" text-anchor="middle" font-family="sans-serif" font-size="16">${nome}</text></svg>`;
  res.type("image/svg+xml").send(svg);
});

// ---------- página inicial ----------
app.use("/fotos", express.static(FOTOS, { index: false, dotfiles: "deny", extensions: [] }));
app.get("/", (req, res) => res.sendFile(path.join(__dirname, "index.html")));

// JSON inválido no corpo
app.use((err, req, res, next) => {
  if (err.type === "entity.parse.failed") return erro422(res, [{ campo: "corpo", erro: "JSON inválido" }]);
  next(err);
});

module.exports = app;
app.carros = carros;

if (require.main === module) {
  const porta = process.env.PORT || 8000;
  app.listen(porta, () => console.log(`API de Carros em http://127.0.0.1:${porta}`));
}
