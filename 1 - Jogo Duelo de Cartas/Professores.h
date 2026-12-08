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
    ProfManzano(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo);
    std::string getClasseMae() const override;
};

// 2. Avelino — O Bardo da Engenharia (controle: atordoa, enfraquece)
class ProfAvelino : public Carta {
public:
    ProfAvelino(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo);
    std::string getClasseMae() const override;
};

// 3. Josivan — O Fantasma de S.O. e Redes (dano continuo, roubo de vida)
class ProfJosivan : public Carta {
public:
    ProfJosivan(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo);
    std::string getClasseMae() const override;
};

// 4. Paulo — O Zen dos Objetos (suporte: cura, escudo, cafe)
class ProfPaulo : public Carta {
public:
    ProfPaulo(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo);
    std::string getClasseMae() const override;
};
