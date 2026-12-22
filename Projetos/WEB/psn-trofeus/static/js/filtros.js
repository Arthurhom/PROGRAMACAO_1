// Filtra a tabela de jogos enquanto você digita ou escolhe uma opção.

export function iniciarFiltros() {
  const campoBusca = document.querySelector("#busca");
  const filtroStatus = document.querySelector("#filtro-status");
  const filtroPlataforma = document.querySelector("#filtro-plataforma");
  const contagem = document.querySelector("#contagem");
  const linhas = document.querySelectorAll("#tabela-jogos tbody tr");

  function filtrar() {
    const busca = campoBusca.value.toLowerCase();
    let visiveis = 0;

    for (const linha of linhas) {
      const nome = linha.dataset.nome.toLowerCase();

      const passaBusca = nome.includes(busca);
      const passaStatus = filtroStatus.value === "" || linha.dataset.status === filtroStatus.value;
      const passaPlataforma =
        filtroPlataforma.value === "" || linha.dataset.plataforma === filtroPlataforma.value;

      const mostrar = passaBusca && passaStatus && passaPlataforma;
      linha.hidden = !mostrar;
      if (mostrar) {
        visiveis++;
      }
    }

    contagem.textContent = `${visiveis} de ${linhas.length} jogos`;
  }

  campoBusca.addEventListener("input", filtrar);
  filtroStatus.addEventListener("change", filtrar);
  filtroPlataforma.addEventListener("change", filtrar);
}
