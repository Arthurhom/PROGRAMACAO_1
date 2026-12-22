// Botões "Baixar Excel" e "Baixar CSV".
// O arquivo é montado pelo Python; aqui só pedimos e salvamos o resultado.

export function iniciarExportar() {
  const botoes = document.querySelectorAll("[data-formato]");

  for (const botao of botoes) {
    botao.addEventListener("click", () => baixar(botao));
  }
}

async function baixar(botao) {
  const textoOriginal = botao.textContent;
  botao.disabled = true;
  botao.textContent = "Gerando... aguarde";

  try {
    const formato = botao.dataset.formato;
    const resposta = await fetch(`/exportar/${formato}`);
    if (!resposta.ok) {
      throw new Error("O servidor não conseguiu gerar o arquivo.");
    }

    // Cria um link invisível apontando para o arquivo e clica nele
    const arquivo = await resposta.blob();
    const link = document.createElement("a");
    link.href = URL.createObjectURL(arquivo);
    link.download = `trofeus-psn.${formato}`;
    link.click();
  } catch (erro) {
    alert("Erro ao exportar: " + erro.message);
  }

  botao.disabled = false;
  botao.textContent = textoOriginal;
}
