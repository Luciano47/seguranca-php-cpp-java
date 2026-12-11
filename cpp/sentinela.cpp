// Sentinela - parte C++: le tentativas.jsonl e bloqueia IP com muitas falhas
// Compilar: g++ -std=c++17 -O2 -o sentinela sentinela.cpp
// Uso: ./sentinela tentativas.jsonl   |   ./sentinela --teste
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
struct Tentativa { std::string ip; bool sucesso; };
static std::string campo(const std::string& linha, const std::string& chave) {
    auto p = linha.find("\"" + chave + "\"");
    if (p == std::string::npos) return "";
    p = linha.find(':', p); if (p == std::string::npos) return "";
    auto i = linha.find('"', p); if (i == std::string::npos) return "";
    auto f = linha.find('"', i + 1); if (f == std::string::npos) return "";
    return linha.substr(i + 1, f - i - 1);
}
static std::vector<std::string> bloqueados(const std::vector<Tentativa>& ts, int limite) {
    std::map<std::string,int> falhas;
    for (auto& t : ts) if (!t.sucesso) falhas[t.ip]++;
    std::vector<std::string> out;
    for (auto& [ip, n] : falhas) if (n >= limite) out.push_back(ip);
    return out;
}
int main(int argc, char** argv) {
    const int LIMITE = 5;
    if (argc > 1 && std::string(argv[1]) == "--teste") {
        std::vector<Tentativa> ts = {{"1.1.1.1",true},{"2.2.2.2",false},{"2.2.2.2",false},
            {"2.2.2.2",false},{"2.2.2.2",false},{"2.2.2.2",false},{"3.3.3.3",false}};
        auto b = bloqueados(ts, LIMITE);
        bool ok = b.size() == 1 && b[0] == "2.2.2.2";
        std::cout << (ok ? "OK - todos os testes passaram\n" : "FALHOU\n");
        return ok ? 0 : 1;
    }
    std::ifstream in(argc > 1 ? argv[1] : "tentativas.jsonl");
    if (!in) { std::cerr << "Arquivo nao encontrado\n"; return 2; }
    std::vector<Tentativa> ts; std::string linha;
    while (std::getline(in, linha)) {
        if (linha.empty()) continue;
        ts.push_back({campo(linha, "ip"), linha.find("\"sucesso\":true") != std::string::npos});
    }
    auto b = bloqueados(ts, LIMITE);
    std::cout << "Tentativas lidas: " << ts.size() << "\n";
    if (b.empty()) std::cout << "Nenhum IP bloqueado.\n";
    for (auto& ip : b) std::cout << "[BLOQUEADO] " << ip << " (" << LIMITE << "+ falhas)\n";
    return b.empty() ? 0 : 1;
}
