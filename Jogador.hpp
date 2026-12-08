#pragma once

#include <algorithm>
#include <string>

// =========================================================
// Jogador.hpp  -  ENCAPSULAMENTO
//
// Guarda a vida (LP), o escudo, os cafes e os efeitos de quem
// esta lutando. Os dados sao PRIVATE: o resto do programa so
// mexe neles pelos metodos publicos, que garantem as regras
// (ex.: a vida nunca fica negativa nem passa do maximo).
//
// O aluno e um Jogador. Os chefes HERDAM de Jogador (Chefes.hpp).
// =========================================================
class Jogador {
private:
    std::string nome;
    int lp;                    // vida atual
    int lpMaximo;              // vida maxima
    int escudo = 0;            // absorve o dano antes da vida
    int cafe = 0;              // "energia" para jogar cartas
    int turnosAtordoado = 0;   // maior que 0 = perde a vez
    int turnosBios = 0;        // maior que 0 = perde 150 LP por turno

public:
    Jogador(const std::string& nome, int lpMaximo)
        : nome(nome), lp(lpMaximo), lpMaximo(lpMaximo) {}

    // Destrutor virtual porque Jogador e classe base dos chefes
    virtual ~Jogador() = default;

    // ----- Getters: so leitura -----
    const std::string& getNome() const { return nome; }
    int getLP() const { return lp; }
    int getLPMaximo() const { return lpMaximo; }
    int getEscudo() const { return escudo; }
    int getCafe() const { return cafe; }
    bool estaVivo() const { return lp > 0; }
    bool estaAtordoado() const { return turnosAtordoado > 0; }
    bool temBiosDanificada() const { return turnosBios > 0; }

    // ----- Vida -----
    // Leva um ataque: o escudo absorve primeiro. Devolve quanto de vida perdeu.
    int receberDano(int dano) {
        int bloqueado = std::min(escudo, dano);
        escudo -= bloqueado;
        int perdido = std::min(lp, dano - bloqueado);
        lp -= perdido;
        return perdido;
    }

    // Perde vida direto, sem passar pelo escudo
    void perderVida(int valor) { lp = std::max(lp - valor, 0); }

    void curar(int valor) { lp = std::min(lp + valor, lpMaximo); }

    // ----- Escudo -----
    void ganharEscudo(int valor) { escudo += valor; }
    void zerarEscudo() { escudo = 0; }

    // ----- Cafe -----
    void definirCafe(int valor) { cafe = valor; }
    void ganharCafe(int valor) { cafe += valor; }

    // So gasta se tiver cafe suficiente. Devolve se conseguiu.
    bool gastarCafe(int valor) {
        if (valor > cafe) return false;
        cafe -= valor;
        return true;
    }

    // ----- Efeitos -----
    void atordoar(int turnos) { turnosAtordoado = std::max(turnosAtordoado, turnos); }
    void passarAtordoamento() { if (turnosAtordoado > 0) turnosAtordoado--; }

    void danificarBios(int turnos) { turnosBios = std::max(turnosBios, turnos); }

    // Chamado no turno do chefe. Devolve o dano da BIOS (0 se estiver tudo ok).
    int sofrerBios() {
        if (turnosBios == 0) return 0;
        turnosBios--;
        perderVida(150);
        return 150;
    }
};
