/**
 * Baixa uma foto de cada carro da Wikimedia Commons para a pasta fotos/.
 *
 * Uso:   npm run fotos            (só baixa as que faltam)
 *        npm run fotos -- --refazer   (baixa todas de novo)
 *
 * Precisa de internet. As fotos são escolhidas pelo nome do carro, então
 * CONFIRA o resultado: se alguma estiver errada, apague o arquivo e coloque
 * a sua em fotos/<id>.jpg. Os créditos ficam em fotos/creditos.json.
 */
const fs = require("fs");
const path = require("path");

const API = "https://commons.wikimedia.org/w/api.php";
const UA = "api-carros/1.0 (projeto de estudo; script local)";
const IGNORAR = /interior|engine|motor|logo|badge|emblem|dashboard|wheel|detail|cockpit|diagram|drawing|map|poster|brochure|advert/i;
const esperar = (ms) => new Promise((r) => setTimeout(r, ms));

const limpar = (html = "") =>
  html.replace(/<[^>]*>/g, "").replace(/&amp;/g, "&").replace(/&quot;/g, '"').replace(/&#0?39;/g, "'").replace(/\s+/g, " ").trim();

// Escolhe o melhor resultado da busca: JPEG grande e que não seja interior, motor, logo etc.
function escolher(resposta) {
  const paginas = Object.values(resposta?.query?.pages ?? {}).sort((a, b) => a.index - b.index);
  for (const p of paginas) {
    const i = p.imageinfo?.[0];
    if (!i || i.mime !== "image/jpeg" || i.width < 800 || IGNORAR.test(p.title)) continue;
    const meta = i.extmetadata ?? {};
    return {
      url: i.thumburl || i.url,
      pagina: i.descriptionurl,
      titulo: p.title,
      autor: limpar(meta.Artist?.value) || "autor desconhecido",
      licenca: limpar(meta.LicenseShortName?.value) || "ver página da foto",
    };
  }
  return null;
}

async function buscar(consulta, f) {
  const params = new URLSearchParams({
    action: "query", format: "json", generator: "search", gsrnamespace: "6", gsrlimit: "10",
    gsrsearch: `${consulta} filetype:bitmap`, prop: "imageinfo", iiprop: "url|mime|size|extmetadata", iiurlwidth: "800",
  });
  let r = await f(`${API}?${params}`, { headers: { "User-Agent": UA } });
  if (r.status === 429) { await esperar(5000); r = await f(`${API}?${params}`, { headers: { "User-Agent": UA } }); }
  if (!r.ok) throw new Error(`Commons respondeu ${r.status}`);
  return escolher(await r.json());
}

async function baixarCarro(c, { pasta, f = fetch }) {
  for (const consulta of [`${c.marca} ${c.modelo} ${c.ano}`, `${c.marca} ${c.modelo}`]) {
    const achada = await buscar(consulta, f);
    if (!achada) continue;
    const r = await f(achada.url, { headers: { "User-Agent": UA } });
    if (!r.ok) throw new Error(`download respondeu ${r.status}`);
    const bytes = Buffer.from(await r.arrayBuffer());
    if (bytes[0] !== 0xff || bytes[1] !== 0xd8) continue; // não é JPEG
    fs.writeFileSync(path.join(pasta, `${c.id}.jpg`), bytes);
    return { arquivo: `${c.id}.jpg`, titulo: achada.titulo, autor: achada.autor, licenca: achada.licenca, pagina: achada.pagina };
  }
  return null;
}

async function main() {
  const app = require("./server");
  const pasta = process.env.FOTOS_DIR || path.join(__dirname, "fotos");
  fs.mkdirSync(pasta, { recursive: true });
  const arquivoCreditos = path.join(pasta, "creditos.json");
  let creditos = {};
  try { creditos = JSON.parse(fs.readFileSync(arquivoCreditos, "utf-8")); } catch { /* primeira vez */ }

  const refazer = process.argv.includes("--refazer");
  const faltou = [];
  let baixadas = 0;
  for (const c of app.carros.values()) {
    if (c.foto_url || (!refazer && fs.existsSync(path.join(pasta, `${c.id}.jpg`)))) continue;
    process.stdout.write(`[${c.id}] ${c.marca} ${c.modelo} ${c.ano}... `);
    try {
      const res = await baixarCarro(c, { pasta });
      if (res) { creditos[c.id] = res; baixadas++; console.log("ok"); }
      else { faltou.push(`${c.marca} ${c.modelo}`); console.log("sem foto"); }
    } catch (e) {
      faltou.push(`${c.marca} ${c.modelo}`);
      console.log(`erro (${e.message})`);
    }
    fs.writeFileSync(arquivoCreditos, JSON.stringify(creditos, null, 2), "utf-8");
    await esperar(1000);
  }
  console.log(`\nBaixadas: ${baixadas}. Sem foto: ${faltou.length}${faltou.length ? " (" + faltou.join(", ") + ")" : ""}.`);
  console.log("Confira as fotos na pasta fotos/ antes de usar: a busca é pelo nome e pode errar o modelo.");
}

module.exports = { escolher, baixarCarro };
if (require.main === module) main();
