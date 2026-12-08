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
    Jogador(const std::string& nome, int lpInicial);

    // Virtual porque Inimigo herda de Jogador
    virtual ~Jogador() = default;

    // ---------- Vida ----------
    const std::string& getNome() const;
    int getLP() const;
    int getLPMaximo() const;
    bool estaVivo() const;

    // Unica porta de entrada para mudar a vida diretamente.
    // Valor negativo = dano, positivo = cura. Retorna quanto realmente mudou.
    int alterarLP(int valor);

    // Dano de ATAQUE: o escudo absorve primeiro. Retorna o dano que passou.
    int receberAtaque(int dano);

    // ---------- Escudo ----------
    int getEscudo() const;
    void ganharEscudo(int valor);
    void zerarEscudo();

    // ---------- Cafe (energia) ----------
    int getCafe() const;
    void definirCafe(int valor);
    void ganharCafe(int valor);
    bool gastarCafe(int custo);
    void bloquearCafe(int quantidade);
    int consumirCafeBloqueado();

    // ---------- Compra de cartas pedida por efeitos ----------
    void pedirCompras(int quantidade);
    int consumirComprasPendentes();

    // ---------- Preguica: proximo ataque mais fraco ----------
    void aplicarPreguica(int reducao);
    int getReducaoPendente() const;
    int calcularDanoAtaque(int danoBase);

    // ---------- Atordoamento: perde a vez ----------
    void atordoar(int turnos);
    bool estaAtordoado() const;
    void consumirAtordoamento();

    // ---------- Corrupcao da BIOS: dano por turno ----------
    void aplicarCorrupcao(int danoPorTurno, int turnos);
    int getCorrupcaoDano() const;
    int getCorrupcaoTurnos() const;
    int processarCorrupcao();
};
