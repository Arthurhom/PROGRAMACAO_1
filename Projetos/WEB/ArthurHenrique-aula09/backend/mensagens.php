<?php
require "config/conexao.php";

$comando   = $conexao->query("SELECT * FROM mensagens ORDER BY id DESC");
$mensagens = $comando->fetchAll();
?>
<!--o começo da página: COPIE do roteiro, 6.2 -->
<table>
  
  <?php foreach ($mensagens as $m): ?>
  <tr>
    <td><?php echo $m["id"]; ?></td>
    <td><?php echo htmlspecialchars($m["nome"]); ?></td>
    <td><?php echo htmlspecialchars($m["mensagem"]); ?></td>
  </tr>
  <?php endforeach; ?>

</table>