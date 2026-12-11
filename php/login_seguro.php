<?php
declare(strict_types=1);
// Sentinela - parte PHP: login seguro + registro de tentativas (JSONL)
// Uso: php login_seguro.php            (demo)
//      php login_seguro.php --teste
function registrar(string $arquivo, string $ip, string $usuario, bool $sucesso): void {
    $linha = json_encode([
        'tempo' => date(DATE_ATOM), 'ip' => $ip,
        'usuario' => $usuario, 'sucesso' => $sucesso,
    ], JSON_UNESCAPED_SLASHES) . PHP_EOL;
    file_put_contents($arquivo, $linha, FILE_APPEND | LOCK_EX);
}
function tentar_login(array $usuarios, string $usuario, string $senha): bool {
    $hash = $usuarios[$usuario] ?? '$2y$10$invalidoinvalidoinvalidoinvalidoinvalidoinvalidoinv';
    return password_verify($senha, $hash);
}
$demo = !in_array('--teste', $argv ?? [], true);
$usuarios = ['luciano' => password_hash('senha-forte-123', PASSWORD_DEFAULT)];
$arquivo = __DIR__ . '/tentativas.jsonl';
$casos = [
    ['203.0.113.10', 'luciano', 'senha-forte-123'],
    ['198.51.100.7', 'luciano', 'errada1'],
    ['198.51.100.7', 'luciano', 'errada2'],
    ['198.51.100.7', 'luciano', 'errada3'],
    ['198.51.100.7', 'luciano', 'errada4'],
    ['198.51.100.7', 'luciano', 'errada5'],
    ['198.51.100.7', 'luciano', 'errada6'],
];
$ok = 0;
foreach ($casos as [$ip, $usuario, $senha]) {
    $sucesso = tentar_login($usuarios, $usuario, $senha);
    if ($demo) registrar($arquivo, $ip, $usuario, $sucesso);
    echo ($sucesso ? '[OK] ' : '[NEGADO] ') . "$usuario de $ip" . PHP_EOL;
    $ok += $sucesso ? 1 : 0;
}
if (!$demo) {
    $passou = $ok === 1;
    echo $passou ? "OK - todos os testes passaram\n" : "FALHOU\n";
    exit($passou ? 0 : 1);
}
echo "Tentativas registradas em tentativas.jsonl (formato que o C++ e o Java leem)\n";
