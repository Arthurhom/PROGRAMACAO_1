<?php
// Recebe o formulário de cad_curso.html
require_once __DIR__ . "/funcoes.php";
exigir_post();

$voltar = "cad_curso.html";
$nome = campo("nome");
$desc = campo("desc");

if ($nome === "" || mb_strlen($nome) > 80) {
    responder(false, "Informe o nome do curso (até 80 caracteres).", $voltar);
}
if (mb_strlen($desc) > 300) {
    responder(false, "A descrição deve ter no máximo 300 caracteres.", $voltar);
}

try {
    $existe = bd_select_one("SELECT id_curso FROM cursos WHERE nome = ?", [$nome]);
    if ($existe) {
        responder(false, "Já existe um curso com esse nome.", $voltar);
    }

    bd_insert(
        "INSERT INTO cursos (nome, descricao) VALUES (?, ?)",
        [$nome, $desc !== "" ? $desc : null]
    );

    responder(true, "Curso cadastrado com sucesso!", $voltar);
} catch (PDOException $e) {
    error_log($e->getMessage());
    responder(false, "Erro ao salvar o curso. Tente novamente.", $voltar);
}
