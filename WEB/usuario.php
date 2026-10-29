<?php
// Recebe o formulário de cad_usuario.html
require_once __DIR__ . "/funcoes.php";
exigir_post();

$voltar = "cad_usuario.html";

$nome      = campo("nome");
$email     = campo("email");
$telefone  = campo("telefone");
$matricula = campo("matricula");
$cursoNome = campo("curso");

// ---------- Validações ----------
if ($nome === "" || mb_strlen($nome) > 80) {
    responder(false, "Informe o nome completo (até 80 caracteres).", $voltar);
}
if (!filter_var($email, FILTER_VALIDATE_EMAIL) || mb_strlen($email) > 230) {
    responder(false, "E-mail inválido.", $voltar);
}
if (!preg_match('/^\d{12}$/', $matricula)) {
    responder(false, "A matrícula deve ter exatamente 12 números.", $voltar);
}
if ($telefone !== "" && mb_strlen($telefone) > 30) {
    responder(false, "Telefone inválido.", $voltar);
}

try {
    // Descobre o id do curso escolhido no select
    $curso = bd_select_one("SELECT id_curso FROM cursos WHERE nome = ?", [$cursoNome]);
    if (!$curso) {
        responder(false, "Curso não encontrado. Cadastre o curso antes.", $voltar);
    }

    // Matrícula já cadastrada?
    if (bd_select_one("SELECT num_matricula FROM usuario WHERE num_matricula = ?", [$matricula])) {
        responder(false, "Essa matrícula já está cadastrada.", $voltar);
    }

    // Grava usuário e vínculo com o curso na mesma transação
    $pdo->beginTransaction();

    bd_insert(
        "INSERT INTO usuario (num_matricula, nome, email, telefone) VALUES (?, ?, ?, ?)",
        [$matricula, $nome, $email, $telefone !== "" ? $telefone : null]
    );

    bd_insert(
        "INSERT INTO cursos_usuario (id_curso, num_matricula, ativo, data_inicio)
         VALUES (?, ?, 'ativo', CURDATE())",
        [$curso["id_curso"], $matricula]
    );

    $pdo->commit();

    responder(true, "Cadastro realizado com sucesso!", "index.html");
} catch (PDOException $e) {
    if ($pdo->inTransaction()) {
        $pdo->rollBack();
    }
    error_log($e->getMessage());
    responder(false, "Erro ao salvar o cadastro. Tente novamente.", $voltar);
}
