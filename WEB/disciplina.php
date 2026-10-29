<?php
// Recebe o formulário de cad_disciplina.html
// Espera: nome, desc, cursos[] (ids de cursos) e prereq[] (ids de disciplinas)
require_once __DIR__ . "/funcoes.php";
exigir_post();

$voltar = "cad_disciplina.html";

$nome    = campo("nome");
$desc    = campo("desc");
$cursos  = ids_post("cursos");
$prereqs = ids_post("prereq");

// ---------- Validações ----------
if ($nome === "" || mb_strlen($nome) > 100) {
    responder(false, "Informe o nome da disciplina (até 100 caracteres).", $voltar);
}
if (mb_strlen($desc) > 300) {
    responder(false, "A descrição deve ter no máximo 300 caracteres.", $voltar);
}
if (count($cursos) === 0) {
    responder(false, "Selecione pelo menos um curso.", $voltar);
}

try {
    // Confere se os cursos e pré-requisitos enviados realmente existem
    foreach ($cursos as $idCurso) {
        if (!bd_select_one("SELECT id_curso FROM cursos WHERE id_curso = ?", [$idCurso])) {
            responder(false, "Curso inválido selecionado.", $voltar);
        }
    }
    foreach ($prereqs as $idPre) {
        if (!bd_select_one("SELECT id_disciplina FROM disciplinas WHERE id_disciplina = ?", [$idPre])) {
            responder(false, "Pré-requisito inválido selecionado.", $voltar);
        }
    }

    $pdo->beginTransaction();

    // 1) A disciplina
    $idDisciplina = bd_insert(
        "INSERT INTO disciplinas (nome_disciplina, descricao_disciplina) VALUES (?, ?)",
        [$nome, $desc !== "" ? $desc : null]
    );

    // 2) Vínculo com os cursos
    foreach ($cursos as $idCurso) {
        bd_insert(
            "INSERT INTO curso_disciplina (id_curso, id_disciplina, data_vinculo)
             VALUES (?, ?, CURDATE())",
            [$idCurso, $idDisciplina]
        );
    }

    // 3) Pré-requisitos: pai = disciplina exigida, filha = a que acabou de ser criada
    foreach ($prereqs as $idPre) {
        bd_insert(
            "INSERT INTO disciplinas_relacionadas (id_disciplina_pai, id_disciplina_filha)
             VALUES (?, ?)",
            [$idPre, $idDisciplina]
        );
    }

    $pdo->commit();

    responder(true, "Disciplina cadastrada com sucesso!", $voltar);
} catch (PDOException $e) {
    if ($pdo->inTransaction()) {
        $pdo->rollBack();
    }
    error_log($e->getMessage());
    responder(false, "Erro ao salvar a disciplina. Tente novamente.", $voltar);
}
