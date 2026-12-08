#pragma once

#include <algorithm>
#include <string>

// =========================================================
// ENCAPSULAMENTO
// Todos os dados do jogador sao privados. Ninguem de fora consegue
// fazer "aluno.lp = 9999": a vida so muda via alterarLP() /
// receberAtaque(), que garantem as regras do jogo (nunca abaixo
// de 0, nunca acima do maximo, escudo absorve dano primeiro...).
// =========================================================
class Jogador {
private:
    std::string nome;
    int lp;                        // Pontos de Vida atuais
    int lpMaximo;                  // Teto de cura

    int escudo = 0;                // Absorve dano do proximo ataque (Calmaria do Banco)
    int cafe = 0;                  // "Energia" para jogar cartas
    int comprasPendentes = 0;      // Cartas que um efeito mandou comprar

    int reducaoProximoAtaque = 0;  // Preguica (Historia Longa do Avelino)
    int turnosAtordoado = 0;       // Atordoamento (Labia Infinita do Avelino)
    int corrupcaoDano = 0;         // BIOS corrompida (Invasao do S.O. do Josivan)
    int corrupcaoTurnos = 0;

    int cafeBloqueado = 0;         // Cafe roubado pelo Vazamento de Memoria

public:
    Jogador(const std::string& nome, int lpInicial)
        : nome(nome), lp(lpInicial), lpMaximo(lpInicial) {}

    // Virtual porque Inimigo herda de Jogador
    virtual ~Jogador() = default;

    // ---------- Vida ----------
    const std::string& getNome() const { return nome; }
    int getLP() const { return lp; }
    int getLPMaximo() const { return lpMaximo; }
    bool estaVivo() const { return lp > 0; }

    // Unica porta de entrada para mudar a vida diretamente.
    // Valor negativo = dano, positivo = cura. Retorna quanto realmente mudou.
    int alterarLP(int valor) {
        int anterior = lp;
        lp = std::clamp(lp + valor, 0, lpMaximo);
        return lp - anterior;
    }

    // Dano de ATAQUE: o escudo absorve primeiro. Retorna o dano que passou.
    int receberAtaque(int dano) {
        int bloqueado = std::min(escudo, dano);
        escudo -= bloqueado;
        return -alterarLP(-(dano - bloqueado));
    }

    // ---------- Escudo ----------
    int getEscudo() const { return escudo; }
    void ganharEscudo(int valor) { escudo += valor; }
    void zerarEscudo() { escudo = 0; }

    // ---------- Cafe (energia) ----------
    int getCafe() const { return cafe; }
    void definirCafe(int valor) { cafe = valor; }
    void ganharCafe(int valor) { cafe += valor; }
    bool gastarCafe(int custo) {
        if (custo > cafe) return false;
        cafe -= custo;
        return true;
    }
    void bloquearCafe(int quantidade) { cafeBloqueado += quantidade; }
    int consumirCafeBloqueado() {
        int n = cafeBloqueado;
        cafeBloqueado = 0;
        return n;
    }

    // ---------- Compra de cartas pedida por efeitos ----------
    void pedirCompras(int quantidade) { comprasPendentes += quantidade; }
    int consumirComprasPendentes() {
        int n = comprasPendentes;
        comprasPendentes = 0;
        return n;
    }

    // ---------- Preguica: proximo ataque mais fraco ----------
    void aplicarPreguica(int reducao) { reducaoProximoAtaque += reducao; }
    int getReducaoPendente() const { return reducaoProximoAtaque; }
    int calcularDanoAtaque(int danoBase) {
        int dano = std::max(0, danoBase - reducaoProximoAtaque);
        reducaoProximoAtaque = 0;
        return dano;
    }

    // ---------- Atordoamento: perde a vez ----------
    void atordoar(int turnos) { turnosAtordoado = std::max(turnosAtordoado, turnos); }
    bool estaAtordoado() const { return turnosAtordoado > 0; }
    void consumirAtordoamento() { if (turnosAtordoado > 0) turnosAtordoado--; }

    // ---------- Corrupcao da BIOS: dano por turno ----------
    void aplicarCorrupcao(int danoPorTurno, int turnos) {
        corrupcaoDano = std::max(corrupcaoDano, danoPorTurno);
        corrupcaoTurnos = std::max(corrupcaoTurnos, turnos);  // reinicia o contador
    }
    int getCorrupcaoDano() const { return corrupcaoDano; }
    int getCorrupcaoTurnos() const { return corrupcaoTurnos; }
    int processarCorrupcao() {
        if (corrupcaoTurnos <= 0) return 0;
        corrupcaoTurnos--;
        int dano = -alterarLP(-corrupcaoDano);
        if (corrupcaoTurnos == 0) corrupcaoDano = 0;
        return dano;
    }
};
