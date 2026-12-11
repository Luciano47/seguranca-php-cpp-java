# Sentinela — Segurança em PHP + C++ + Java

Um mesmo sistema de defesa contra **força bruta em login**, dividido
nas três linguagens, conversando por um arquivo `tentativas.jsonl`
(uma tentativa por linha, em JSON):

```
PHP (site)  ──registra──▶  tentativas.jsonl  ──lê──▶  C++ (bloqueia IP)
                                              └──lê──▶  Java (relatório de risco)
```

## PHP — a porta de entrada (`php/login_seguro.php`)
Login com `password_hash`/`password_verify` (senha nunca em texto
puro) e registro de cada tentativa (IP, usuário, sucesso/falha).

```bash
php php/login_seguro.php           # demo: gera php/tentativas.jsonl
php php/login_seguro.php --teste
```

## C++ — o guarda (`cpp/sentinela.cpp`)
Lê as tentativas e **bloqueia IP com 5+ falhas** (código de saída
`1` quando bloqueia — pronto pra automação/firewall).

```bash
g++ -std=c++17 -O2 -o sentinela cpp/sentinela.cpp
./sentinela php/tentativas.jsonl
./sentinela --teste
```

## Java — o analista (`java/RelatorioRisco.java`)
Lê as tentativas e gera o **relatório de risco por IP**
(BAIXO / MÉDIO / ALTO / CRÍTICO).

```bash
cd java && javac RelatorioRisco.java
java RelatorioRisco ../php/tentativas.jsonl
java RelatorioRisco --teste
```

## Teste da demo
Na demo, o usuário legítimo entra (1 sucesso) e o atacante erra
6 vezes do mesmo IP: o C++ bloqueia esse IP e o Java marca o
risco dele como **CRÍTICO**. Cada parte tem seu `--teste`.
