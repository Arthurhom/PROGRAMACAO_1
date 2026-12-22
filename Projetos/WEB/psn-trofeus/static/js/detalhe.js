// Ao clicar em um jogo, busca os troféus dele no Python e mostra uma tabela.

import { escapar } from "./utils.js";

const NOMES_TIPO = {
  platinum: "Platina",
  gold: "Ouro",
  silver: "Prata",
  bronze: "Bronze",
};

const titulo = document.querySelector("#detalhe-titulo");
const corpo = document.querySelector("#detalhe-corpo");
const caixaPendentes = document.querySelector("#so-pendentes");

let trofeus = []; // troféus do jogo que está aberto

export function iniciarDetalhe() {
  const linhas = document.querySelectorAll("#tabela-jogos tbody tr");

  for (const linha of linhas) {
    linha.addEventListener("click", () => abrirJogo(linha));
  }

  caixaPendentes.addEventListener("change", mostrarTabela);
}

async function abrirJogo(linha) {
  // Destaca a linha clicada
  document.querySelector("#tabela-jogos tr.selecionado")?.classList.remove("selecionado");
  linha.classList.add("selecionado");

  titulo.textContent = `Troféus: ${linha.dataset.nome} (${linha.dataset.plataforma})`;
  corpo.innerHTML = "<p class='suave'>Carregando... (a PSN pode demorar alguns segundos)</p>";
  document.querySelector("#detalhe").scrollIntoView({ behavior: "smooth" });

  const id = encodeURIComponent(linha.dataset.id);
  const plataforma = encodeURIComponent(linha.dataset.plataformaApi);
  const resposta = await fetch(`/api/jogos/${id}/trofeus?plataforma=${plataforma}`);
  const dados = await resposta.json();

  if (!resposta.ok) {
    corpo.innerHTML = `<p class="erro">${escapar(dados.erro)}</p>`;
    return;
  }

  trofeus = dados;
  mostrarTabela();
}

function mostrarTabela() {
  let lista = trofeus;

  if (caixaPendentes.checked) {
    // Só os que faltam, dos mais fáceis (mais jogadores têm) para os mais difíceis
    lista = trofeus
      .filter((t) => !t.conquistado)
      .sort((a, b) => (b.raridade ?? 0) - (a.raridade ?? 0));
  }

  let linhas = "";
  for (const t of lista) {
    const icone = t.icone ? `<img class="icone" src="${escapar(t.icone)}" alt="">` : "";
    const grupo = t.grupo === "default" ? "Jogo base" : "DLC " + t.grupo;
    const raridade = t.raridade == null ? "" : t.raridade.toFixed(1) + "%";

    linhas += `
      <tr class="${t.conquistado ? "" : "pendente"}">
        <td>${icone}</td>
        <td>${t.conquistado ? "✔" : "–"}</td>
        <td>${NOMES_TIPO[t.tipo] ?? escapar(t.tipo)}</td>
        <td><b>${escapar(t.nome)}</b><br><span class="suave">${escapar(t.descricao)}</span></td>
        <td>${escapar(grupo)}</td>
        <td>${escapar(t.data)}</td>
        <td class="num">${raridade}</td>
        <td>${escapar(t.raridade_nivel)}</td>
      </tr>`;
  }

  corpo.innerHTML = `
    <div class="tabela-rolagem">
      <table>
        <thead>
          <tr>
            <th></th><th></th><th>Tipo</th><th>Troféu</th>
            <th>Grupo</th><th>Data</th><th class="num">Raridade</th><th>Nível</th>
          </tr>
        </thead>
        <tbody>${linhas}</tbody>
      </table>
    </div>`;
}
