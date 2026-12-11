import java.io.*;
import java.nio.file.*;
import java.util.*;
// Sentinela - parte Java: le tentativas.jsonl e gera relatorio de risco por IP
// Compilar/rodar: javac RelatorioRisco.java && java RelatorioRisco tentativas.jsonl
// Teste: java RelatorioRisco --teste
public class RelatorioRisco {
    record Tentativa(String ip, boolean sucesso) {}
    static String campo(String linha, String chave) {
        int p = linha.indexOf("\"" + chave + "\"");
        if (p < 0) return "";
        int i = linha.indexOf('"', linha.indexOf(':', p));
        int f = linha.indexOf('"', i + 1);
        return (i < 0 || f < 0) ? "" : linha.substring(i + 1, f);
    }
    static Map<String, int[]> resumir(List<Tentativa> ts) {
        Map<String, int[]> mapa = new TreeMap<>();
        for (Tentativa t : ts) {
            int[] c = mapa.computeIfAbsent(t.ip(), k -> new int[2]);
            c[t.sucesso() ? 0 : 1]++;
        }
        return mapa;
    }
    static String nivel(int falhas) {
        if (falhas >= 5) return "CRITICO";
        if (falhas >= 3) return "ALTO";
        if (falhas >= 1) return "MEDIO";
        return "BAIXO";
    }
    public static void main(String[] args) throws Exception {
        if (args.length > 0 && args[0].equals("--teste")) {
            var ts = List.of(new Tentativa("1.1.1.1", true),
                new Tentativa("2.2.2.2", false), new Tentativa("2.2.2.2", false),
                new Tentativa("2.2.2.2", false), new Tentativa("2.2.2.2", false),
                new Tentativa("2.2.2.2", false));
            var r = resumir(ts);
            boolean ok = r.get("2.2.2.2")[1] == 5 && nivel(5).equals("CRITICO") && nivel(0).equals("BAIXO");
            System.out.println(ok ? "OK - todos os testes passaram" : "FALHOU");
            System.exit(ok ? 0 : 1);
        }
        Path arquivo = Path.of(args.length > 0 ? args[0] : "tentativas.jsonl");
        List<Tentativa> ts = new ArrayList<>();
        for (String linha : Files.readAllLines(arquivo)) {
            if (linha.isBlank()) continue;
            ts.add(new Tentativa(campo(linha, "ip"), linha.contains("\"sucesso\":true")));
        }
        System.out.println("=== Relatorio de risco por IP ===");
        resumir(ts).forEach((ip, c) -> System.out.printf(
            "%s  sucessos=%d falhas=%d risco=%s%n", ip, c[0], c[1], nivel(c[1])));
    }
}
