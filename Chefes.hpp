#pragma once

#include <raylib.h>

#include <memory>
#include <string>
#include <vector>

#include "Jogador.hpp"

// =========================================================
// Chefes.hpp  -  HERANCA + POLIMORFISMO
//
//     Jogador  ->  Chefe  ->  BugDeCompilacao (e os outros 3)
//
// Chefe HERDA de Jogador: ja ganha vida, atordoamento e BIOS.
// Acrescenta o que so chefe tem: figura, fala e o ataque.
// Cada chefe sobrescreve atacar() do seu jeito.
// =========================================================
class Chefe : public Jogador {
protected:
    int turno = 0;   // quantos turnos o chefe ja jogou nesta luta

    // Ataca o aluno e monta o texto que aparece na tela
    std::string bater(Jogador& aluno, int dano, const std::string& frase) {
        int perdido = aluno.receberDano(dano);
        return frase + "  Voce perdeu " + std::to_string(perdido) + " LP!";
    }

    // ===== Cada chefe ataca de um jeito (virtual puro) =====
    virtual std::string atacar(Jogador& aluno) = 0;

public:
    Chefe(const std::string& nome, int lp) : Jogador(nome, lp) {}

    virtual std::string getFala() const = 0;
    virtual Color getCor() const = 0;
    virtual std::vector<std::string> getFigura() const = 0;

    // Turno do chefe. A regra e a mesma para todos:
    // 1) a BIOS danificada tira vida; 2) se estiver atordoado, perde a vez;
    // 3) senao, ataca (e ai cada chefe faz do seu jeito).
    std::string jogarTurno(Jogador& aluno) {
        turno++;
        std::string texto;
        if (sofrerBios() > 0) texto = "BIOS danificada: -150 LP no chefe. ";
        if (!estaVivo()) return texto;

        if (estaAtordoado()) {
            passarAtordoamento();
            return texto + getNome() + " esta atordoado e perdeu a vez!";
        }
        return texto + atacar(aluno);
    }

    // Desenha a figura em pixel-art: cada letra vira um quadrado colorido
    void desenhar(int x, int y, int tamanho) const {
        std::vector<std::string> figura = getFigura();
        for (int linha = 0; linha < (int)figura.size(); linha++) {
            for (int coluna = 0; coluna < (int)figura[linha].size(); coluna++) {
                char letra = figura[linha][coluna];
                if (letra == '.') continue;   // '.' = transparente
                Color cor = letra == 'K' ? BLACK : letra == 'W' ? WHITE : letra == 'Y' ? YELLOW : getCor();
                DrawRectangle(x + coluna * tamanho, y + linha * tamanho, tamanho, tamanho, cor);
            }
        }
    }
};

// ===================== CHEFE 1 ===========================
// A cada 3 turnos da um "erro fatal" com o dobro de dano.
class BugDeCompilacao : public Chefe {
public:
    BugDeCompilacao() : Chefe("BUG DE COMPILACAO", 1400) {}

    std::string getFala() const override {
        return "erro: esperado ';' antes de '}'. Ninguem compila nada sem passar por mim!";
    }
    Color getCor() const override { return RED; }
    std::vector<std::string> getFigura() const override {
        return {
            "...K........K...",
            "....K......K....",
            ".....KKKKKK.....",
            "....KXXXXXXK....",
            "...KXXXXXXXXK...",
            "K.KXWWXXXXWWXK.K",
            ".KXXWKXXXXKWXXK.",
            "..KXXXXXXXXXXK..",
            "KKKXXXXXXXXXXKKK",
            "..KXXXKKKKXXXK..",
            ".K.KXXXXXXXXK.K.",
            "K...KKKKKKKK...K",
        };
    }

protected:
    std::string atacar(Jogador& aluno) override {
        if (turno % 3 == 0) return bater(aluno, 400, "BUG: ERRO FATAL! Nada compila!");
        return bater(aluno, 200, "BUG: referencia indefinida para 'main'.");
    }
};

// ===================== CHEFE 2 ===========================
// Bate forte, mas as vezes trava sozinho e perde a vez.
class FalhaDeSegmentacao : public Chefe {
public:
    FalhaDeSegmentacao() : Chefe("FALHA DE SEGMENTACAO", 1800) {}

    std::string getFala() const override {
        return "Falha de segmentacao! Eu bato muito forte... quando nao travo.";
    }
    Color getCor() const override { return PURPLE; }
    std::vector<std::string> getFigura() const override {
        return {
            "................",
            "..XXXXXXXXXXXX..",
            ".XKKKKKKKKKKKKX.",
            ".XKWWKKKKKKWWKX.",
            ".XKWKKKKKKKKWKX.",
            ".XKKKKKYKKKKKKX.",
            ".XKKKKYKKKKKKKX.",
            ".XKKKKKYYKKKKKX.",
            ".XKKWWWWWWWWKKX.",
            ".XKKKKKKKYKKKKX.",
            "..XXXXXXXXXXXX..",
            "..W.W.W..W.W.W..",
        };
    }

protected:
    std::string atacar(Jogador& aluno) override {
        if (GetRandomValue(1, 100) <= 30) return "FALHA: o programa travou e o chefe perdeu a vez!";
        return bater(aluno, 380, "FALHA: *ponteiro = NULL;");
    }
};

// ===================== CHEFE 3 ===========================
// A memoria vaza: o ataque cresce +60 a cada turno.
class VazamentoDeMemoria : public Chefe {
public:
    VazamentoDeMemoria() : Chefe("VAZAMENTO DE MEMORIA", 2000) {}

    std::string getFala() const override {
        return "new int[1000000]; e o delete?? Eu fico mais forte a cada turno!";
    }
    Color getCor() const override { return SKYBLUE; }
    std::vector<std::string> getFigura() const override {
        return {
            "......XXXX......",
            "....XXXXXXXX....",
            "...XXXXXXXXXX...",
            "..XXWWXXXXWWXX..",
            "..XXWKXXXXWKXX..",
            ".XXXXXXXXXXXXXX.",
            ".XXXXXKKKKXXXXX.",
            "XXXXXXXXXXXXXXXX",
            "XXXXXXXXXXXXXXXX",
            "X.XXX..X..XX.X.X",
            "..X....X.....X..",
            "..X..........X..",
        };
    }

protected:
    std::string atacar(Jogador& aluno) override {
        int dano = 150 + 60 * turno;
        return bater(aluno, dano, "VAZAMENTO: new sem delete!");
    }
};

// ===================== CHEFE FINAL =======================
// Com metade da vida ou menos entra na fase "TEMPO ACABANDO" e bate mais forte.
class ProvaFinal : public Chefe {
public:
    ProvaFinal() : Chefe("A PROVA FINAL", 2800) {}

    bool tempoAcabando() const { return getLP() * 2 <= getLPMaximo(); }

    std::string getFala() const override {
        return "Eu sou a Prova Final: 10 questoes, sem consulta e sem cola. Boa sorte!";
    }
    Color getCor() const override { return tempoAcabando() ? ORANGE : LIGHTGRAY; }
    std::vector<std::string> getFigura() const override {
        return {
            "..WWWWWWWWWW....",
            "..WXXXXXXXXWW...",
            "..WWWWWWWWWWWW..",
            "..WXXXXXXXXXXW..",
            "..WWYKWWWWKYWW..",
            "..WWKKWWWWKKWW..",
            "..WXXXXXXXXXXW..",
            "..WWWWKKKKWWWW..",
            "..WXXXXXXXXXXW..",
            "..WWWWWWWWWWWW..",
            "..WXXXXXXXXXXW..",
            "..WWWWWWWWWWWW..",
        };
    }

protected:
    std::string atacar(Jogador& aluno) override {
        if (tempoAcabando()) return bater(aluno, 500, "PROVA: TEMPO ACABANDO! Faltam 5 minutos!");
        return bater(aluno, 300, "PROVA: a questao 7 vale 3 pontos!");
    }
};

// =========================================================
// Os 4 chefes em ordem. Devolve um ponteiro para a BASE (Chefe).
// =========================================================
const int TOTAL_CHEFES = 4;

inline std::unique_ptr<Chefe> criarChefe(int numero) {
    switch (numero) {
        case 0:  return std::make_unique<BugDeCompilacao>();
        case 1:  return std::make_unique<FalhaDeSegmentacao>();
        case 2:  return std::make_unique<VazamentoDeMemoria>();
        default: return std::make_unique<ProvaFinal>();
    }
}
