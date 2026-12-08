#pragma once

#include <raylib.h>

#include <memory>
#include <string>
#include <vector>

#include "Baralho.h"
#include "Cartas.h"
#include "Jogador.h"

// =========================================================
// INIMIGOS (os chefes do jogo)
//
// Inimigo HERDA de Jogador: ganha de graca vida, escudo,
// atordoamento, preguica e BIOS corrompida — tudo encapsulado.
// E acrescenta o que so chefe tem: figura, fala de entrada,
// "intencao" (proxima acao mostrada na tela) e a acao do turno.
//
// Hierarquia:  Jogador -> Inimigo -> FalhaDeSegmentacao
// =========================================================

// O que o chefe vai fazer no proximo turno (mostrado na caixa "PROXIMA ACAO")
struct Intencao {
    std::string acao;     // "ATAQUE", "VAI TRAVAR", "VAZAMENTO"...
    int dano = 0;         // dano previsto (0 = nao ataca)
    std::string detalhe;  // explicacao curta
};

class Inimigo : public Jogador {
private:
    int turnoNaLuta = 0;

protected:
    Intencao intencao;

    int getTurnoNaLuta() const;
    static const std::string& sortear(const std::vector<std::string>& frases);

    // Ataque padrao: aplica preguica, escudo do aluno, e monta o texto da mensagem
    std::string atacar(Jogador& aluno, int danoBase, const std::string& frase);

    // ===== POLIMORFISMO: cada chefe DEVE implementar =====
    virtual std::string planejar() = 0;                                      // define a intencao
    virtual std::string executarAcao(Jogador& aluno, Baralho& baralho) = 0;  // faz a acao

public:
    Inimigo(const std::string& nome, int lp);
    ~Inimigo() override = default;
    virtual const std::vector<std::string>& getFigura(int quadro) const = 0;
    virtual std::string getFalaEntrada() const = 0;
    virtual Color getCorTema() const = 0;
    const Intencao& getIntencao() const;

    // Comeco do turno do aluno: o chefe decide (e mostra) o que vai fazer.
    // Retorna um evento especial (ex.: mudanca de fase) ou "".
    std::string iniciarTurno();

    // Metodo-modelo: as regras comuns ficam aqui (BIOS, atordoamento)
    // e so a parte especifica de cada chefe e virtual (executarAcao).
    std::string jogarTurno(Jogador& aluno, Baralho& baralho);
};

// ======================= CHEFE 1 =========================
class BugDeCompilacao : public Inimigo {
private:
    int ataque = 200;

public:
    BugDeCompilacao();
    const std::vector<std::string>& getFigura(int quadro) const override;
    std::string getFalaEntrada() const override;
    Color getCorTema() const override;

protected:
    std::string planejar() override;
    std::string executarAcao(Jogador& aluno, Baralho& baralho) override;
};

// ======================= CHEFE 2 =========================
class FalhaDeSegmentacao : public Inimigo {
private:
    bool vaiTravar = false;

public:
    FalhaDeSegmentacao();
    const std::vector<std::string>& getFigura(int quadro) const override;
    std::string getFalaEntrada() const override;
    Color getCorTema() const override;

protected:
    std::string planejar() override;
    std::string executarAcao(Jogador& aluno, Baralho& baralho) override;
};

// ======================= CHEFE 3 =========================
class VazamentoDeMemoria : public Inimigo {
private:
    int vazamentos = 0;
    int danoDoAtaque() const;

public:
    VazamentoDeMemoria();
    const std::vector<std::string>& getFigura(int quadro) const override;
    std::string getFalaEntrada() const override;
    Color getCorTema() const override;

protected:
    std::string planejar() override;
    std::string executarAcao(Jogador& aluno, Baralho& baralho) override;
};

// ===================== CHEFE FINAL =======================
class ProvaFinal : public Inimigo {
private:
    bool fase2 = false;
    int ataqueDoTempo = 400;

    // Fase 2: a folha da prova "pega fogo" (troca as cores da figura)
    static std::vector<std::string> emChamas(std::vector<std::string> figura);

public:
    ProvaFinal();
    const std::vector<std::string>& getFigura(int quadro) const override;
    std::string getFalaEntrada() const override;
    Color getCorTema() const override;

protected:
    std::string planejar() override;
    std::string executarAcao(Jogador& aluno, Baralho& baralho) override;
};

// =========================================================
// Os 4 chefes em ordem. Devolve ponteiro para a BASE.
// =========================================================
const int TOTAL_ETAPAS = 4;

std::unique_ptr<Inimigo> criarChefe(int etapa);
