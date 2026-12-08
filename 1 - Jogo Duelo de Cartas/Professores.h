#pragma once

#include <raylib.h>

#include <string>

#include "Carta.h"

// =========================================================
// HERANCA EM NIVEIS
// Cada professor e uma classe intermediaria: herda de Carta e
// define o que TODAS as cartas dele tem em comum (cor, nome do
// professor, ATK/DEF). Elas continuam ABSTRATAS, porque nao
// implementam aplicarEfeito() nem getIcone() — quem implementa
// sao as cartas concretas em Cartas.h / Cartas.cpp.
// =========================================================

// 1. Augusto Manzano — O Purista de C++ (dano bruto)
class ProfManzano : public Carta {
public:
    // Construtor do professor: completa o que todas as cartas dele tem em comum
    // (ATQ 2500 / DEF 1000, vermelho). A carta filha so passa nome, tipo, descricao e custo.
    ProfManzano(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo);

    // Texto do Raio-X: mostra que este professor herda de Carta.
    std::string getClasseMae() const override;
};

// 2. Avelino — O Bardo da Engenharia (controle: atordoa, enfraquece)
class ProfAvelino : public Carta {
public:
    // Construtor do professor: completa o que todas as cartas dele tem em comum
    // (ATQ 1200 / DEF 2200, laranja). A carta filha so passa nome, tipo, descricao e custo.
    ProfAvelino(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo);

    // Texto do Raio-X: mostra que este professor herda de Carta.
    std::string getClasseMae() const override;
};

// 3. Josivan — O Fantasma de S.O. e Redes (dano continuo, roubo de vida)
class ProfJosivan : public Carta {
public:
    // Construtor do professor: completa o que todas as cartas dele tem em comum
    // (ATQ 1600 / DEF 1500, azul). A carta filha so passa nome, tipo, descricao e custo.
    ProfJosivan(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo);

    // Texto do Raio-X: mostra que este professor herda de Carta.
    std::string getClasseMae() const override;
};

// 4. Paulo — O Zen dos Objetos (suporte: cura, escudo, cafe)
class ProfPaulo : public Carta {
public:
    // Construtor do professor: completa o que todas as cartas dele tem em comum
    // (ATQ 1000 / DEF 2800, verde). A carta filha so passa nome, tipo, descricao e custo.
    ProfPaulo(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo);

    // Texto do Raio-X: mostra que este professor herda de Carta.
    std::string getClasseMae() const override;
};
