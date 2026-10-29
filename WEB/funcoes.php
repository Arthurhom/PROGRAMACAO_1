<?php
// Funções auxiliares usadas por todos os handlers de cadastro
require_once __DIR__ . "/conec.php";

// Garante que a página só seja acessada via POST
function exigir_post() {
    if ($_SERVER["REQUEST_METHOD"] !== "POST") {
        http_response_code(405);
        exit("Método não permitido.");
    }
}

// Lê um campo do POST já sem espaços nas pontas
function campo($nome) {
    return trim($_POST[$nome] ?? "");
}

// Lê um array do POST (checkboxes) e mantém só inteiros positivos
function ids_post($nome) {
    $valores = $_POST[$nome] ?? [];
    if (!is_array($valores)) {
        return [];
    }
    $ids = array_filter($valores, fn($v) => ctype_digit((string)$v) && (int)$v > 0);
    return array_values(array_unique(array_map("intval", $ids)));
}

// Mostra uma resposta simples e encerra o script
function responder($ok, $mensagem, $voltar = "index.html") {
    $titulo = $ok ? "Sucesso" : "Ops, algo deu errado";
    $msg = htmlspecialchars($mensagem, ENT_QUOTES, "UTF-8");
    $link = htmlspecialchars($voltar, ENT_QUOTES, "UTF-8");

    http_response_code($ok ? 200 : 400);
    echo "<!DOCTYPE html><html lang='pt-br'><head><meta charset='UTF-8'>
          <meta name='viewport' content='width=device-width, initial-scale=1.0'>
          <title>StudyTree</title>
          <link href='https://cdn.jsdelivr.net/npm/bootstrap@5.3.8/dist/css/bootstrap.min.css' rel='stylesheet'>
          </head><body class='container py-5'>
          <h2>$titulo</h2><p>$msg</p>
          <a class='btn btn-primary' href='$link'>Voltar</a>
          </body></html>";
    exit;
}
