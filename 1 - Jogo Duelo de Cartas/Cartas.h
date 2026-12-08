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

// Furia do 1% (2 cafes): 400 de dano no chefe.
class FuriaDo1Porcento : public ProfManzano {
public:
    FuriaDo1Porcento();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// Zero Cortado (1 cafe): 150 de dano, ou 300 se o chefe estiver atordoado.
class ZeroCortado : public ProfManzano {
public:
    ZeroCortado();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// Codigo Purista (3 cafes): 700 de dano no chefe e o aluno perde 150 de vida.
class CodigoPurista : public ProfManzano {
public:
    CodigoPurista();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// ======================= AVELINO =========================

// Labia Infinita (2 cafes): atordoa o chefe por 1 turno.
class LabiaInfinita : public ProfAvelino {
public:
    LabiaInfinita();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// Historia Longa (1 cafe): 150 de dano e o proximo ataque do chefe perde 150 (preguica).
class HistoriaLonga : public ProfAvelino {
public:
    HistoriaLonga();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// Causo de Engenharia (1 cafe): compra 2 cartas.
class CausoDeEngenharia : public ProfAvelino {
public:
    CausoDeEngenharia();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// ======================= JOSIVAN =========================

// Invasao do S.O. (2 cafes): 100 de dano agora e BIOS corrompida: 150 por turno durante 3 turnos.
class InvasaoDoSO : public ProfJosivan {
public:
    InvasaoDoSO();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// DDoS Silencioso (2 cafes): 300 de dano no chefe e cura 100 do aluno.
class DDoSSilencioso : public ProfJosivan {
public:
    DDoSSilencioso();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// Matar Processo (1 cafe): 200 de dano no chefe.
class MatarProcesso : public ProfJosivan {
public:
    MatarProcesso();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// ======================== PAULO ==========================

// Paz Interior (2 cafes): cura 500 de vida do aluno.
class PazInterior : public ProfPaulo {
public:
    PazInterior();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// Calmaria do Banco (1 cafe): 300 de escudo para o aluno.
class CalmariaDoBanco : public ProfPaulo {
public:
    CalmariaDoBanco();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// Pausa pro Joguinho (de graca): +1 cafe e compra 1 carta.
class PausaProJoguinho : public ProfPaulo {
public:
    PausaProJoguinho();
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// =================== CARTAS LENDARIAS ====================
// So aparecem como RECOMPENSA depois de vencer um chefe.
// Sobrescrevem ehLendaria() -> moldura dourada.

// Ponteiro Selvagem (2 cafes): dano aleatorio entre 100 e 900.
class PonteiroSelvagem : public ProfManzano {
public:
    PonteiroSelvagem();
    bool ehLendaria() const override;
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// Palestra de 3 Horas (3 cafes): atordoa o chefe por 2 turnos.
class PalestraDe3Horas : public ProfAvelino {
public:
    PalestraDe3Horas();
    bool ehLendaria() const override;
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// Acesso Total (3 cafes): 200 de dano e BIOS corrompida: 250 por turno durante 3 turnos.
class AcessoTotal : public ProfJosivan {
public:
    AcessoTotal();
    bool ehLendaria() const override;
    const std::vector<std::string>& getIcone() const override;
    std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) override;
};

// Encapsulamento (2 cafes): 500 de escudo e cura 200 do aluno.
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

// Aviso (1 cafe, maldicao): nao faz nada e sai do baralho quando e jogada.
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

// Fabrica de cartas: recebe um numero (0 a 11 comuns, 12 a 15 lendarias) e
// devolve a carta como ponteiro para a classe base Carta.
std::unique_ptr<Carta> criarCarta(int id);

// Baralho inicial: 2 copias de cada uma das 12 cartas comuns (24 cartas).
// O vector guarda ponteiros para Carta, mas cada um aponta para uma carta diferente.
std::vector<std::unique_ptr<Carta>> criarBaralhoInicial();
