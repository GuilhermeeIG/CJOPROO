#include "Professores.h"

ProfManzano::ProfManzano(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo)
    : Carta(nome, "PROF. MANZANO", tipo, descricao, custo, 2500, 1000, RED) {}

std::string ProfManzano::getClasseMae() const { return "ProfManzano : Carta"; }

ProfAvelino::ProfAvelino(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo)
    : Carta(nome, "PROF. AVELINO", tipo, descricao, custo, 1200, 2200, ORANGE) {}

std::string ProfAvelino::getClasseMae() const { return "ProfAvelino : Carta"; }

ProfJosivan::ProfJosivan(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo)
    : Carta(nome, "PROF. JOSIVAN", tipo, descricao, custo, 1600, 1500, BLUE) {}

std::string ProfJosivan::getClasseMae() const { return "ProfJosivan : Carta"; }

ProfPaulo::ProfPaulo(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo)
    : Carta(nome, "PROF. PAULO", tipo, descricao, custo, 1000, 2800, GREEN) {}

std::string ProfPaulo::getClasseMae() const { return "ProfPaulo : Carta"; }
