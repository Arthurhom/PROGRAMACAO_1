// Testes rápidos: npm test
const test = require("node:test");
const fs = require("node:fs");
const os = require("node:os");
const path = require("node:path");
const assert = require("node:assert");

let servidor, base;
test.before(async () => {
  const pasta = fs.mkdtempSync(path.join(os.tmpdir(), "fotos-"));
  process.env.FOTOS_DIR = pasta;
  fs.writeFileSync(path.join(pasta, "1.jpg"), Buffer.from([0xff, 0xd8, 0xff]));
  fs.writeFileSync(path.join(pasta, "creditos.json"), JSON.stringify({ 1: { autor: "Fulano", licenca: "CC BY-SA 4.0", pagina: "https://commons.wikimedia.org/x" } }));
  const app = require("./server");
  await new Promise((r) => (servidor = app.listen(0, r)));
  base = `http://127.0.0.1:${servidor.address().port}`;
});
test.after(() => { servidor.close(); });

const novo = { marca: "Renault", modelo: "Kwid", ano: 2024, cor: "Branco", categoria: "Hatch", motor: "1.0", potencia_cv: 71, combustivel: "Flex", cambio: "Manual", portas: 4, quilometragem: 5000 };
const enviar = (metodo, url, corpo) =>
  fetch(base + url, { method: metodo, headers: { "content-type": "application/json" }, body: corpo ? JSON.stringify(corpo) : undefined });

test("lista e filtros", async () => {
  const todos = await (await fetch(base + "/carros")).json();
  assert.ok(todos.length >= 60);
  assert.ok(new Set(todos.map((c) => c.marca)).size >= 20);
  assert.ok(todos.every((c) => !("preco" in c)));
  assert.ok(todos.some((c) => c.decada === 1970) && todos.some((c) => c.decada === 2020));
  const suvs = await (await fetch(base + "/carros?categoria=suv")).json();
  assert.ok(suvs.length > 3 && suvs.every((c) => c.categoria === "SUV"));
  assert.equal((await fetch(base + "/carros?ano=abc")).status, 422);
  assert.equal((await fetch(base + "/carros?paga_ipva=talvez")).status, 422);
  assert.equal((await fetch(base + "/carros?decada=70")).status, 200);
});

test("IPVA e décadas", async () => {
  const isentos = await (await fetch(base + "/carros?paga_ipva=false")).json();
  const pagantes = await (await fetch(base + "/carros?paga_ipva=true")).json();
  assert.equal(isentos.length + pagantes.length, (await (await fetch(base + "/carros")).json()).length);
  assert.ok(isentos.every((c) => c.ano <= 2007));
  assert.ok(pagantes.every((c) => c.ano >= 2008));
  assert.ok(isentos.some((c) => c.modelo === "Fusca 1300"));
  assert.ok(pagantes.some((c) => c.modelo === "Dolphin" && /elétricos/.test(c.ipva_motivo)));
  const setenta = await (await fetch(base + "/carros?decada=1970")).json();
  assert.ok(setenta.length >= 5 && setenta.every((c) => c.decada === 1970 && !c.paga_ipva));
});

test("0 a 100 km/h", async () => {
  const todos = await (await fetch(base + "/carros")).json();
  assert.ok(todos.every((c) => c.zero_a_cem === null || c.zero_a_cem > 0));
  assert.ok(todos.filter((c) => c.zero_a_cem === null).length <= 5);
  const rapidos = await (await fetch(base + "/carros?zero_a_cem_max=5")).json();
  assert.ok(rapidos.length >= 5 && rapidos.every((c) => c.zero_a_cem <= 5));
  assert.ok(rapidos.some((c) => c.modelo === "Seal"));
  assert.equal((await fetch(base + "/carros?zero_a_cem_max=rapido")).status, 422);
  assert.equal((await enviar("POST", "/carros", { ...novo, zero_a_cem: -1 })).status, 422);
  const criado = await (await enviar("POST", "/carros", { ...novo, zero_a_cem: 12.3 })).json();
  assert.equal(criado.zero_a_cem, 12.3);
  assert.equal((await (await enviar("POST", "/carros", novo)).json()).zero_a_cem, null);
});

test("foto real quando existe, senão o desenho", async () => {
  const [com, sem] = [await (await fetch(base + "/carros/1")).json(), await (await fetch(base + "/carros/2")).json()];
  assert.equal(com.imagem_url, "/fotos/1.jpg");
  assert.equal(com.foto_credito.autor, "Fulano");
  assert.equal(sem.imagem_url, "/carros/2/imagem");
  assert.equal(sem.foto_credito, null);
  assert.equal((await fetch(base + "/fotos/1.jpg")).status, 200);
  assert.equal((await fetch(base + "/fotos/2.jpg")).status, 404);
  assert.equal((await fetch(base + "/fotos/creditos.json")).status, 200);
});

test("criar, atualizar, remover", async () => {
  const criado = await enviar("POST", "/carros", novo);
  assert.equal(criado.status, 201);
  const { id, imagem_url } = await criado.json();
  assert.equal(imagem_url, `/carros/${id}/imagem`);
  assert.equal((await enviar("PUT", `/carros/${id}`, { ...novo, cor: "Preto" })).status, 200);
  assert.equal((await enviar("DELETE", `/carros/${id}`)).status, 204);
  assert.equal((await fetch(base + `/carros/${id}`)).status, 404);
});

test("validação", async () => {
  assert.equal((await enviar("POST", "/carros", { ...novo, ano: 1800 })).status, 422);
  assert.equal((await enviar("POST", "/carros", { marca: "x" })).status, 422);
  assert.equal((await fetch(base + "/carros", { method: "POST", headers: { "content-type": "application/json" }, body: "{" })).status, 422);
  assert.equal((await fetch(base + "/carros/abc")).status, 422);
  assert.equal((await fetch(base + "/carros/999")).status, 404);
});

test("imagem SVG e páginas", async () => {
  const r = await fetch(base + "/carros/1/imagem");
  assert.match(r.headers.get("content-type"), /image\/svg\+xml/);
  assert.equal((await fetch(base + "/carros/999/imagem")).status, 404);
  assert.equal((await fetch(base + "/")).status, 200);
});
