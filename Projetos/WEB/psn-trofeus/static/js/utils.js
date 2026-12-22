// Funções pequenas que mais de um arquivo usa.

// Troca caracteres especiais por texto seguro.
// Sem isso, um jogo chamado "<b>Teste</b>" seria interpretado como HTML.
export function escapar(texto) {
  return String(texto ?? "")
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");
}
