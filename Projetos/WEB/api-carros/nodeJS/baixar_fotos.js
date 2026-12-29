// =============================================================================
// baixar_fotos.js: baixa uma foto de cada carro da Wikimedia Commons
// =============================================================================
// Como usar (precisa de internet):
//   node baixar_fotos.js            baixa só as fotos que faltam
//   node baixar_fotos.js --refazer  baixa todas de novo
//
// A Wikimedia Commons é um acervo público de imagens. Muitas têm licença livre, mas exigem
// que se dê o crédito ao autor: por isso este script também grava os créditos
// em fotos/creditos.json, e a página os mostra.
//
// A busca é feita pelo NOME do carro, então confira as fotos: se alguma estiver errada,
// apague o arquivo (fotos/<id>.jpg) e rode de novo, ou coloque a sua no lugar.

const fs = require("fs");
const carros = require("./carros.json");

// Endereço da API de busca da Wikimedia Commons.
const API = "https://commons.wikimedia.org/w/api.php";

// "User-Agent" é o nome com que o programa se apresenta ao site. A Wikimedia pede que scripts
// se identifiquem (com um contato, se possível) e costuma limitar mais os que não se identificam.
// Você pode definir seu e-mail na variável FOTOS_CONTATO (no Windows: set FOTOS_CONTATO=voce@exemplo.com).
const UA = `api-carros (projeto de estudo; ${process.env.FOTOS_CONTATO || "sem contato"})`;

// Palavras que indicam foto que NÃO é do carro inteiro (interior, motor, logotipo...) e que
// queremos descartar. O \b nas pontas exige a palavra inteira: assim "map" não descarta
// "Maple", e "engine" não descarta "Engineering". O "i" no final ignora maiúsculas e minúsculas.
const IGNORAR = /\b(interior|engine|logo|badge|emblem|dashboard|wheel|cockpit|diagram|drawing|map|poster)\b/i;

// Pausa o programa por "ms" milissegundos. setTimeout só agenda uma ação para depois, então
// embrulhamos numa Promise para poder usar "await esperar(1500)" e fazer o código "dormir".
const esperar = (ms) => new Promise((r) => setTimeout(r, ms));

// Tira os acentos e deixa em minúsculas: "Brasília" vira "brasilia". normalize("NFD") separa cada
// letra do seu acento, e o replace apaga os acentos soltos (os códigos \u0300 a \u036f).
// Serve para comparar nomes sem se enrolar com acentos (o título da foto pode vir sem eles).
const semAcento = (s) => s.normalize("NFD").replace(/[\u0300-\u036f]/g, "").toLowerCase();

// Os dados da Wikimedia vêm com pedaços de HTML (ex.: o autor vem como <a href=...>Maria</a>).
// Isto tira as tags (/<[^>]*>/g = "tudo entre < e >"), troca "&amp;" por "&" e apara os espaços.
// O "html = ''" é o valor padrão: se vier vazio, não dá erro.
const limpar = (html = "") => html.replace(/<[^>]*>/g, "").replace(/&amp;/g, "&").trim();

// Faz um pedido à internet. A Wikimedia limita quantos pedidos se pode fazer por minuto: passou
// do limite, ela responde com o status 429 ("muitos pedidos"). Quando isso acontece, esperamos
// e tentamos de novo, esperando cada vez mais (10 s, 20 s, 30 s...), até 5 tentativas.
async function pedir(url) {
  for (let tentativa = 1; tentativa <= 5; tentativa++) {
    const resposta = await fetch(url, { headers: { "User-Agent": UA } });
    if (resposta.status !== 429) {
      // Deu certo (ou deu outro tipo de erro, que quem chamou trata). Mesmo assim esperamos
      // 1,5 segundo antes de devolver, para não bombardear o site com pedidos seguidos:
      // este ritmo lento é o que evita ser bloqueado.
      await esperar(1500);
      return resposta;
    }
    await esperar(tentativa * 10000);
  }
  // Acabaram as tentativas. Criamos um erro e marcamos nele "limite: true", para o programa
  // principal saber que é caso de parar e tentar mais tarde, e não de seguir para o próximo carro.
  throw Object.assign(new Error("a Wikimedia está limitando os pedidos (429)"), { limite: true });
}

// Procura uma foto do carro. Só aceita uma foto que seja JPEG grande, não seja interior/motor/
// logotipo e tenha o nome do modelo no título. Devolve os dados da foto, ou null se não achar.
async function acharFoto(carro) {
  // Primeira palavra do modelo, sem acento: "Fusca 1300" vira "fusca". O título da foto precisa
  // conter essa palavra. É o que impede a foto de um carro qualquer entrar no lugar do certo.
  const nome = semAcento(carro.modelo.split(" ")[0]);

  // Tenta duas buscas, da mais específica para a mais geral: com o ano ("Fiat Argo 2023") e,
  // se nada servir, sem o ano ("Fiat Argo"), porque nem toda foto tem o ano no título.
  for (const busca of [`${carro.marca} ${carro.modelo} ${carro.ano}`, `${carro.marca} ${carro.modelo}`]) {
    // Os parâmetros da busca. URLSearchParams monta o texto "action=query&format=json&..." e
    // cuida de converter espaços e acentos para o formato aceito em endereços.
    //   action=query, format=json   pede uma consulta e a resposta em JSON
    //   generator=search            usa a busca como ponto de partida
    //   gsrnamespace=6              procura só entre arquivos (imagens), não entre páginas de texto
    //   gsrlimit=30                 traz até 30 resultados (assim há mais chances de achar uma boa foto)
    //   gsrsearch                   o texto buscado; "filetype:bitmap" limita a imagens (fotos)
    //   prop=imageinfo / iiprop     para cada imagem, traz endereço, tipo, tamanho e dados do autor/licença
    //   iiurlwidth=960              pede uma miniatura de 960 px de largura: é uma largura padrão
    //                               do site, e leve (a original poderia ter vários megabytes)
    const params = new URLSearchParams({
      action: "query", format: "json", generator: "search", gsrnamespace: "6", gsrlimit: "30",
      gsrsearch: `${busca} filetype:bitmap`, prop: "imageinfo", iiprop: "url|mime|size|extmetadata", iiurlwidth: "960",
    });
    // Faz o pedido e lê a resposta como JSON. O "await" duplo é porque são duas etapas
    // assíncronas: primeiro chegar a resposta, depois ler o seu conteúdo.
    const dados = await (await pedir(`${API}?${params}`)).json();

    // A API devolve os resultados num objeto, sem garantia de ordem. Cada um tem um "index"
    // com a posição de relevância; ordenamos por ele para olhar primeiro os melhores.
    // O "?." e o "?? {}" evitam erro quando não houve nenhum resultado.
    const paginas = Object.values(dados.query?.pages ?? {}).sort((a, b) => a.index - b.index);

    for (const p of paginas) {
      const info = p.imageinfo?.[0];
      // A foto serve se: é JPEG, tem pelo menos 600 px de largura (para não ficar pixelada),
      // o título não tem palavras da lista IGNORAR, e o título tem o nome do modelo.
      const bom = info?.mime === "image/jpeg" && info.width >= 600 && !IGNORAR.test(p.title) && semAcento(p.title).includes(nome);
      if (bom) {
        return {
          // Endereço da miniatura de 960 px; se não existir (imagem original menor), usa a original.
          url: info.thumburl || info.url,
          titulo: p.title,
          // Dados do crédito. Se algum estiver vazio, escrevemos um texto neutro no lugar.
          autor: limpar(info.extmetadata?.Artist?.value) || "autor desconhecido",
          licenca: limpar(info.extmetadata?.LicenseShortName?.value) || "ver página da foto",
          pagina: info.descriptionurl,
        };
      }
    }
  }
  return null;
}

// O programa principal: percorre os carros e baixa a foto de cada um.
async function main() {
  // Garante que a pasta fotos/ existe (recursive evita erro se ela já existir).
  fs.mkdirSync("fotos", { recursive: true });

  // Se o comando tiver "--refazer", baixa mesmo as fotos que já existem.
  const refazer = process.argv.includes("--refazer");

  // Carrega os créditos já gravados, para não perder os das fotos baixadas antes.
  let creditos = {};
  try { creditos = JSON.parse(fs.readFileSync("fotos/creditos.json", "utf-8")); } catch { /* primeira vez: ainda não existe */ }

  const pendentes = []; // os carros para os quais não foi possível baixar foto
  for (const carro of carros) {
    const arquivo = `fotos/${carro.id}.jpg`;
    // Pula o carro se ele já tem uma foto_url cadastrada, ou se a foto já foi baixada
    // (a não ser que você tenha pedido --refazer). É isso que permite rodar o script várias
    // vezes e ele continuar de onde parou.
    if (carro.foto_url || (fs.existsSync(arquivo) && !refazer)) continue;

    // Mostra o andamento. process.stdout.write (e não console.log) não quebra a linha,
    // para o resultado ("ok", "sem foto"...) aparecer logo depois na mesma linha.
    process.stdout.write(`[${carro.id}] ${carro.marca} ${carro.modelo} ${carro.ano}... `);
    try {
      const foto = await acharFoto(carro);
      // "foto && (...)": se não achou foto (null), nem tenta baixar. Senão, baixa a imagem.
      const imagem = foto && (await pedir(foto.url));
      // Sem foto, ou com download que falhou, cai no catch abaixo com a mensagem "sem foto".
      if (!imagem?.ok) throw new Error("sem foto");
      // Salva os bytes da imagem em fotos/<id>.jpg.
      fs.writeFileSync(arquivo, Buffer.from(await imagem.arrayBuffer()));
      // Separa o endereço da imagem (url) dos demais dados: só o crédito vai para o arquivo
      // de créditos, porque o endereço da miniatura não é mais necessário.
      const { url, ...credito } = foto;
      creditos[carro.id] = credito;
      // Grava os créditos a cada foto, e não só no final: assim, se você interromper o script
      // no meio (Ctrl+C), nada do que já foi baixado fica sem o seu crédito.
      fs.writeFileSync("fotos/creditos.json", JSON.stringify(creditos, null, 2));
      console.log("ok");
    } catch (erro) {
      pendentes.push(`${carro.marca} ${carro.modelo}`);
      console.log(erro.message);
      // Se foi o limite da Wikimedia, para o programa todo: insistir só pioraria o bloqueio.
      if (erro.limite) break; // não adianta insistir: espere uns 10 minutos
    }
  }
  // Resumo final.
  console.log(pendentes.length ? `\nPendentes: ${pendentes.join(", ")}. Rode de novo mais tarde.` : "\nTodas as fotos baixadas.");
}

main();
