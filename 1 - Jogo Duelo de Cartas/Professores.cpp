// =========================================================
// Professores.cpp: os construtores dos 4 professores (classes intermediarias).
// Cada professor define o que as cartas dele tem em comum: ATQ/DEF e cor.
// =========================================================
#include "Professores.h"

// Construtor do professor: completa o que todas as cartas dele tem em comum
// (ATQ 2500 / DEF 1000, vermelho). A carta filha so passa nome, tipo, descricao e custo.
ProfManzano::ProfManzano(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo)
    : Carta(nome, "PROF. MANZANO", tipo, descricao, custo, 2500, 1000, RED) {}

// Texto do Raio-X: mostra que este professor herda de Carta.
std::string ProfManzano::getClasseMae() const { return "ProfManzano : Carta"; }

// Construtor do professor: completa o que todas as cartas dele tem em comum
// (ATQ 1200 / DEF 2200, laranja). A carta filha so passa nome, tipo, descricao e custo.
ProfAvelino::ProfAvelino(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo)
    : Carta(nome, "PROF. AVELINO", tipo, descricao, custo, 1200, 2200, ORANGE) {}

// Texto do Raio-X: mostra que este professor herda de Carta.
std::string ProfAvelino::getClasseMae() const { return "ProfAvelino : Carta"; }

// Construtor do professor: completa o que todas as cartas dele tem em comum
// (ATQ 1600 / DEF 1500, azul). A carta filha so passa nome, tipo, descricao e custo.
ProfJosivan::ProfJosivan(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo)
    : Carta(nome, "PROF. JOSIVAN", tipo, descricao, custo, 1600, 1500, BLUE) {}

// Texto do Raio-X: mostra que este professor herda de Carta.
std::string ProfJosivan::getClasseMae() const { return "ProfJosivan : Carta"; }

// Construtor do professor: completa o que todas as cartas dele tem em comum
// (ATQ 1000 / DEF 2800, verde). A carta filha so passa nome, tipo, descricao e custo.
ProfPaulo::ProfPaulo(const std::string& nome, const std::string& tipo, const std::string& descricao, int custo)
    : Carta(nome, "PROF. PAULO", tipo, descricao, custo, 1000, 2800, GREEN) {}

// Texto do Raio-X: mostra que este professor herda de Carta.
std::string ProfPaulo::getClasseMae() const { return "ProfPaulo : Carta"; }
