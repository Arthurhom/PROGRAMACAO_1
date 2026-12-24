// Testa o script de download com a Wikimedia simulada (sem internet).
const test = require("node:test");
const assert = require("node:assert");
const fs = require("node:fs");
const os = require("node:os");
const path = require("node:path");
const { escolher, baixarCarro } = require("./baixar_fotos");

const pagina = (index, title, mime = "image/jpeg", width = 2000) => ({
  index, title,
  imageinfo: [{ mime, width, thumburl: `https://x/${index}.jpg`, descriptionurl: "https://commons.wikimedia.org/p", extmetadata: { Artist: { value: '<a href="#">Ana &amp; Rui</a>' }, LicenseShortName: { value: "CC BY-SA 4.0" } } }],
});

test("escolhe a primeira foto boa e ignora interior, logo, PNG e imagem pequena", () => {
  const r = escolher({ query: { pages: {
    1: pagina(3, "File:Fusca 1974.jpg"),
    2: pagina(1, "File:Fusca interior.jpg"),
    3: pagina(2, "File:Fusca logo.jpg"),
    4: pagina(4, "File:Fusca.png", "image/png"),
    5: pagina(5, "File:Fusca pequeno.jpg", "image/jpeg", 300),
  } } });
  assert.equal(r.titulo, "File:Fusca 1974.jpg");
  assert.equal(r.autor, "Ana & Rui");
  assert.equal(r.licenca, "CC BY-SA 4.0");
  assert.equal(escolher({ query: { pages: { 1: pagina(1, "File:Fusca interior.jpg") } } }), null);
  assert.equal(escolher({}), null);
});

test("baixa a foto, grava o arquivo e usa a segunda busca se a primeira falhar", async () => {
  const pasta = fs.mkdtempSync(path.join(os.tmpdir(), "bf-"));
  const consultas = [];
  const f = async (url) => {
    if (url.includes("api.php")) {
      const q = new URL(url).searchParams.get("gsrsearch");
      consultas.push(q);
      return { ok: true, status: 200, json: async () => (q.includes("1974") ? {} : { query: { pages: { 1: pagina(1, "File:Fusca.jpg") } } }) };
    }
    return { ok: true, status: 200, arrayBuffer: async () => Uint8Array.from([0xff, 0xd8, 0xff, 0xe0]).buffer };
  };
  const res = await baixarCarro({ id: 15, marca: "Volkswagen", modelo: "Fusca 1300", ano: 1974 }, { pasta, f });
  assert.equal(consultas.length, 2);
  assert.match(consultas[0], /1974/);
  assert.equal(res.arquivo, "15.jpg");
  assert.ok(fs.existsSync(path.join(pasta, "15.jpg")));
});

test("descarta download que não é JPEG", async () => {
  const pasta = fs.mkdtempSync(path.join(os.tmpdir(), "bf-"));
  const f = async (url) => url.includes("api.php")
    ? { ok: true, status: 200, json: async () => ({ query: { pages: { 1: pagina(1, "File:A.jpg") } } }) }
    : { ok: true, status: 200, arrayBuffer: async () => Uint8Array.from([1, 2, 3]).buffer };
  assert.equal(await baixarCarro({ id: 1, marca: "A", modelo: "B", ano: 2000 }, { pasta, f }), null);
  assert.ok(!fs.existsSync(path.join(pasta, "1.jpg")));
});
