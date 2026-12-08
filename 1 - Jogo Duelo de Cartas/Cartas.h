#pragma once

#include <raylib.h>

#include <memory>
#include <string>
#include <vector>

#include "Jogador.h"
#include "Professores.h"

// =========================================================
// POLIMORFISMO
// As 12 cartas concretas. Cada uma sobrescreve (override)
// aplicarEfeito() e getIcone() com a sua propria versao.
// O Jogo.cpp so faz carta->aplicarEfeito(aluno, chefe) — e o C++
// decide em tempo de execucao QUAL efeito roda.
//
// Legenda da arte: '.' vazio, K preto, W branco, R/r vermelho,
// Y amarelo, O laranja, B/b azul, G/g verde, L/D cinza, P roxo, C cafe.
// =========================================================

// ======================= MANZANO =========================

class FuriaDo1Porcento : public ProfManzano {
public:
    FuriaDo1Porcento();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class ZeroCortado : public ProfManzano {
public:
    ZeroCortado();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class CodigoPurista : public ProfManzano {
public:
    CodigoPurista();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// ======================= AVELINO =========================

class LabiaInfinita : public ProfAvelino {
public:
    LabiaInfinita();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class HistoriaLonga : public ProfAvelino {
public:
    HistoriaLonga();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class CausoDeEngenharia : public ProfAvelino {
public:
    CausoDeEngenharia();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// ======================= JOSIVAN =========================

class InvasaoDoSO : public ProfJosivan {
public:
    InvasaoDoSO();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class DDoSSilencioso : public ProfJosivan {
public:
    DDoSSilencioso();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class MatarProcesso : public ProfJosivan {
public:
    MatarProcesso();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// ======================== PAULO ==========================

class PazInterior : public ProfPaulo {
public:
    PazInterior();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class CalmariaDoBanco : public ProfPaulo {
public:
    CalmariaDoBanco();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class PausaProJoguinho : public ProfPaulo {
public:
    PausaProJoguinho();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// =================== CARTAS LENDARIAS ====================
// So aparecem como RECOMPENSA depois de vencer um chefe.
// Sobrescrevem ehLendaria() -> moldura dourada.

class PonteiroSelvagem : public ProfManzano {
public:
    PonteiroSelvagem();
    bool ehLendaria() const override;
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class PalestraDe3Horas : public ProfAvelino {
public:
    PalestraDe3Horas();
    bool ehLendaria() const override;
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class AcessoTotal : public ProfJosivan {
public:
    AcessoTotal();
    bool ehLendaria() const override;
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

class Encapsulamento : public ProfPaulo {
public:
    Encapsulamento();
    bool ehLendaria() const override;
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// ===================== MALDICAO ==========================
// Os chefes colocam Avisos no seu baralho. Ela herda DIRETO
// de Carta (nao e de nenhum professor) e sobrescreve ehMaldicao().

class Aviso : public Carta {
public:
    Aviso();
    bool ehMaldicao() const override;
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// =========================================================
// "Fabrica" de cartas por numero: 0..11 comuns, 12..15 lendarias.
// Devolve um ponteiro para a CLASSE BASE (Carta).
// =========================================================
const int CARTAS_COMUNS = 12;
const int CARTAS_TOTAL = 16;

std::unique_ptr<Carta> criarCarta(int id);

// Baralho inicial: 2 copias de cada carta comum (24 cartas).
// O vector guarda ponteiros para a CLASSE BASE (Carta), mas cada
// elemento e, na verdade, uma carta concreta diferente.
std::vector<std::unique_ptr<Carta>> criarBaralhoInicial();
