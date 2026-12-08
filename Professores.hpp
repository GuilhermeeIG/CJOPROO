#pragma once

#include <raylib.h>

#include <memory>
#include <string>

#include "Carta.hpp"
#include "Jogador.hpp"

// =========================================================
// Professores.hpp  -  HERANCA + POLIMORFISMO
//
// Heranca em 3 niveis:
//     Carta  ->  ProfManzano  ->  FuriaDo1Porcento
//     (base)     (professor)      (carta de verdade)
//
// A classe do professor so preenche o que e igual em todas as
// cartas dele (nome do professor e cor). Cada carta herda do
// seu professor e escreve o proprio aplicarEfeito (override).
// =========================================================

// ------------------- OS 4 PROFESSORES --------------------
class ProfManzano : public Carta {
public:
    ProfManzano(const std::string& nome, const std::string& descricao, int custo)
        : Carta(nome, "PROF. MANZANO", descricao, custo, RED) {}
};

class ProfAvelino : public Carta {
public:
    ProfAvelino(const std::string& nome, const std::string& descricao, int custo)
        : Carta(nome, "PROF. AVELINO", descricao, custo, ORANGE) {}
};

class ProfJosivan : public Carta {
public:
    ProfJosivan(const std::string& nome, const std::string& descricao, int custo)
        : Carta(nome, "PROF. JOSIVAN", descricao, custo, BLUE) {}
};

class ProfPaulo : public Carta {
public:
    ProfPaulo(const std::string& nome, const std::string& descricao, int custo)
        : Carta(nome, "PROF. PAULO", descricao, custo, DARKGREEN) {}
};

// ============ CARTAS DO MANZANO: dano forte ==============
class FuriaDo1Porcento : public ProfManzano {
public:
    FuriaDo1Porcento() : ProfManzano("FURIA DO 1%", "Causa 400\nde dano.", 2) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        int dano = chefe.receberDano(400);
        return "Furia do 1%: o chefe perdeu " + std::to_string(dano) + " LP!";
    }
};

class ZeroCortado : public ProfManzano {
public:
    ZeroCortado() : ProfManzano("ZERO\nCORTADO", "Causa 150\nde dano.", 1) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        int dano = chefe.receberDano(150);
        return "Zero Cortado: o chefe perdeu " + std::to_string(dano) + " LP!";
    }
};

class CodigoPurista : public ProfManzano {
public:
    CodigoPurista() : ProfManzano("CODIGO\nPURISTA", "Causa 700\nde dano, mas\nvoce perde\n150 LP.", 3) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        int dano = chefe.receberDano(700);
        aluno.perderVida(150);
        return "Codigo Purista: o chefe perdeu " + std::to_string(dano) + " LP e voce perdeu 150!";
    }
};

// ========== CARTAS DO AVELINO: conversa e controle ========
class LabiaInfinita : public ProfAvelino {
public:
    LabiaInfinita() : ProfAvelino("LABIA\nINFINITA", "O chefe fica\natordoado e\nperde a vez.", 2) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        chefe.atordoar(1);
        return "Labia Infinita: o chefe ficou ATORDOADO e vai perder a vez!";
    }
};

class HistoriaLonga : public ProfAvelino {
public:
    HistoriaLonga() : ProfAvelino("HISTORIA\nLONGA", "Causa 200\nde dano.", 1) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        int dano = chefe.receberDano(200);
        return "Historia Longa: o chefe dormiu na aula e perdeu " + std::to_string(dano) + " LP!";
    }
};

class PalestraDe3Horas : public ProfAvelino {
public:
    PalestraDe3Horas() : ProfAvelino("PALESTRA\nDE 3 HORAS", "O chefe perde\n2 vezes.", 3) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        chefe.atordoar(2);
        return "Palestra de 3 Horas: o chefe vai perder 2 vezes!";
    }
};

// ========== CARTAS DO JOSIVAN: hacker de sistemas ==========
class InvasaoDoSO : public ProfJosivan {
public:
    InvasaoDoSO() : ProfJosivan("INVASAO\nDO S.O.", "Danifica a\nBIOS: o chefe\nperde 150 LP\npor 3 turnos.", 2) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        chefe.danificarBios(3);
        return "Invasao do S.O.: BIOS do chefe danificada! -150 LP por 3 turnos.";
    }
};

class DDoSSilencioso : public ProfJosivan {
public:
    DDoSSilencioso() : ProfJosivan("DDOS\nSILENCIOSO", "Causa 300\nde dano e\ncura 100 LP.", 2) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        int dano = chefe.receberDano(300);
        aluno.curar(100);
        return "DDoS Silencioso: o chefe perdeu " + std::to_string(dano) + " LP e voce curou 100!";
    }
};

class MatarProcesso : public ProfJosivan {
public:
    MatarProcesso() : ProfJosivan("MATAR\nPROCESSO", "Causa 200\nde dano.", 1) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        int dano = chefe.receberDano(200);
        return "kill -9: o chefe perdeu " + std::to_string(dano) + " LP!";
    }
};

// ========== CARTAS DO PAULO: cura e protecao ===============
class PazInterior : public ProfPaulo {
public:
    PazInterior() : ProfPaulo("PAZ\nINTERIOR", "Voce cura\n500 LP.", 2) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        aluno.curar(500);
        return "Paz Interior: voce respirou fundo e curou 500 LP.";
    }
};

class CalmariaDoBanco : public ProfPaulo {
public:
    CalmariaDoBanco() : ProfPaulo("CALMARIA\nDO BANCO", "Ganha 300\nde escudo.", 1) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        aluno.ganharEscudo(300);
        return "Calmaria do Banco: voce ganhou 300 de escudo.";
    }
};

class PausaProJoguinho : public ProfPaulo {
public:
    PausaProJoguinho() : ProfPaulo("PAUSA PRO\nJOGUINHO", "Ganha +2\ncafes agora.", 1) {}

    std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) override {
        aluno.ganharCafe(2);
        return "Pausa pro Joguinho: +2 cafes!";
    }
};

// =========================================================
// Sorteia uma das 12 cartas. Devolve um ponteiro para a BASE
// (Carta): quem recebe nao precisa saber qual carta e.
// =========================================================
inline std::unique_ptr<Carta> sortearCarta() {
    switch (GetRandomValue(0, 11)) {
        case 0:  return std::make_unique<FuriaDo1Porcento>();
        case 1:  return std::make_unique<ZeroCortado>();
        case 2:  return std::make_unique<CodigoPurista>();
        case 3:  return std::make_unique<LabiaInfinita>();
        case 4:  return std::make_unique<HistoriaLonga>();
        case 5:  return std::make_unique<PalestraDe3Horas>();
        case 6:  return std::make_unique<InvasaoDoSO>();
        case 7:  return std::make_unique<DDoSSilencioso>();
        case 8:  return std::make_unique<MatarProcesso>();
        case 9:  return std::make_unique<PazInterior>();
        case 10: return std::make_unique<CalmariaDoBanco>();
        default: return std::make_unique<PausaProJoguinho>();
    }
}
