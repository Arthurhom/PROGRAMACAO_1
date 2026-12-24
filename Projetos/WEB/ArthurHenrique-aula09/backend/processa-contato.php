<?php
 
date_default_timezone_set("America/Sao_Paulo");
 
$nome     = $_POST["nome"] ?? "";
$email    = $_POST["email"] ?? "";
$assunto  = $_POST["assunto"] ?? "";
$mensagem = $_POST["mensagem"] ?? "";

if ($nome === "") {
exit("Nada chegou do formulário. Envie pela página: ../frontend/index.html");
}
require "config/conexao.php";

$sql = "INSERT INTO mensagens (nome, email, assunto, mensagem)
        VALUES (?, ?, ?, ?)";

$comando = $conexao->prepare($sql);
$comando->execute([$nome, $email, $assunto, $mensagem]);

$numero = $conexao->lastInsertId();
 
$limite = 500;
$hoje   = date("d/m/Y");
$hora   = date("H:i");
 
$tamanho = mb_strlen($mensagem);
$sobra   = $limite - $tamanho;
 
$carimbo = "Recebida em " . $hoje . " às " . $hora . ".";
 
// Tudo o que veio do usuário e vai para a tela passa por htmlspecialchars.
$nomeSeguro     = htmlspecialchars($nome);
$emailSeguro    = htmlspecialchars($email);
$mensagemSegura = htmlspecialchars($mensagem);
 
// O assunto vem do value do <option>; aqui ele vira o texto bonito.
// O valor sai da nossa própria lista, por isso não precisa de htmlspecialchars.
$rotulos = [
    "duvida"   => "Uma dúvida",
    "trabalho" => "Uma proposta de trabalho",
    "outro"    => "Outro",
];
$assuntoTexto = $rotulos[$assunto] ?? "Outro";
 
?>
<!DOCTYPE html>
<html lang="pt-BR">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Mensagem recebida — Arthur Henrique Oliveira Melo</title>
  <link rel="stylesheet" href="../frontend/css/estilo.css">
</head>
<body>
 
  <header>
    <h1>Arthur Henrique Oliveira Melo</h1>
    <p>Estudante de Ciências da Computação</p>
  </header>
 
  <main>
    <section id="resposta">
      <h2>Obrigado, <?php echo $nomeSeguro; ?>!</h2>
 
      <p class="aviso">Mensagem nº <?php echo $numero; ?> guardada.
          <?php echo $carimbo; ?></p>
 
      <p>Vou responder no e-mail <strong><?php echo $emailSeguro; ?></strong>.</p>
 
      <p>Assunto: <?php echo $assuntoTexto; ?></p>
 
      <p>A sua mensagem tem <?php echo $tamanho; ?> caracteres
        — sobraram <?php echo $sobra; ?> dos <?php echo $limite; ?>.</p>
 
      <blockquote><?php echo $mensagemSegura; ?></blockquote>
 
      <p><a href="../frontend/index.html#contato">← Voltar para a página</a></p>
    </section>
  </main>
 
  <footer>
    <p>Arthur Henrique Oliveira Melo &middot; 2026 &middot; ARA0062 &middot; Newton Paiva</p>
  </footer>
 
</body>
</html>