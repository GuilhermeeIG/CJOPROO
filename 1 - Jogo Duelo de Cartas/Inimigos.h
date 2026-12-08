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

    // Em qual turno da luta estamos (1, 2, 3...). Os chefes usam para alternar ataques.
    int getTurnoNaLuta() const;

    // Escolhe uma frase aleatoria da lista (para variar as mensagens).
    static const std::string& sortear(const std::vector<std::string>& frases);

    // Ataque padrao de todo chefe: aplica a preguica, passa pelo escudo do aluno
    // e monta a mensagem com o dano (ex.: "BUG: erro... -200 LP!").
    std::string atacar(Jogador& aluno, int danoBase, const std::string& frase);

    // ===== POLIMORFISMO: cada chefe DEVE implementar =====
    // Cada chefe decide o proximo ataque e preenche a intencao (virtual puro).
    virtual std::string planejar() = 0;                                      // define a intencao

    // Cada chefe faz o seu ataque do jeito dele (virtual puro).
    virtual std::string executarAcao(Jogador& aluno, Baralho& baralho) = 0;  // faz a acao

public:
    // Construtor: um Inimigo E um Jogador (heranca), entao so repassa nome e vida.
    Inimigo(const std::string& nome, int lp);
    ~Inimigo() override = default;

    // Desenho do chefe; "quadro" alterna entre 2 desenhos para animar (virtual puro).
    virtual const std::vector<std::string>& getFigura(int quadro) const = 0;

    // Frase que o chefe fala quando aparece (virtual puro).
    virtual std::string getFalaEntrada() const = 0;

    // Cor do chefe, usada nas explosoes (virtual puro).
    virtual Color getCorTema() const = 0;

    // Devolve o que o chefe vai fazer (mostrado na caixa PROXIMA ACAO).
    const Intencao& getIntencao() const;

    // Chamado no comeco do turno do aluno: conta o turno e manda o chefe planejar.
    // Devolve um evento especial (ex.: a Prova Final mudando de fase) ou "".
    std::string iniciarTurno();

    // Turno do chefe (metodo-modelo): as regras iguais para todos ficam aqui
    // (dano da BIOS, atordoamento e fim do escudo) e a parte diferente de cada
    // chefe fica no executarAcao(), que e virtual.
    std::string jogarTurno(Jogador& aluno, Baralho& baralho);
};

// ======================= CHEFE 1 =========================
// Chefe 1 (1400 LP): fica mais forte a cada ataque e poe Avisos no seu baralho.
class BugDeCompilacao : public Inimigo {
private:
    int ataque = 200;

public:
    // Construtor: nome e vida do chefe (repassados para Inimigo).
    BugDeCompilacao();

    // Os 2 desenhos do chefe (16x12). O Jogo troca o quadro a cada 0,4 s e
    // isso faz a animacao. static: os desenhos sao criados uma vez so.
    const std::vector<std::string>& getFigura(int quadro) const override;

    // Frase que aparece na tela de apresentacao do chefe.
    std::string getFalaEntrada() const override;

    // Cor do chefe (usada nas explosoes).
    Color getCorTema() const override;

protected:
    // Planeja: a cada 3 turnos, o ataque com Aviso; nos outros, o ataque normal.
    std::string planejar() override;

    // Executa o plano: poe um Aviso no descarte, ou ataca e fica 50 mais forte.
    std::string executarAcao(Jogador& aluno, Baralho& baralho) override;
};

// ======================= CHEFE 2 =========================
// Chefe 2 (1800 LP): bate forte, mas as vezes trava; a cada 4 turnos quebra o escudo.
class FalhaDeSegmentacao : public Inimigo {
private:
    bool vaiTravar = false;

public:
    // Construtor: nome e vida do chefe (repassados para Inimigo).
    FalhaDeSegmentacao();

    // Os 2 desenhos do chefe (16x12). O Jogo troca o quadro a cada 0,4 s e
    // isso faz a animacao. static: os desenhos sao criados uma vez so.
    const std::vector<std::string>& getFigura(int quadro) const override;

    // Frase que aparece na tela de apresentacao do chefe.
    std::string getFalaEntrada() const override;

    // Cor do chefe (usada nas explosoes).
    Color getCorTema() const override;

protected:
    // Planeja: 30% de chance de travar (a partir do 2o turno); a cada 4 turnos
    // quebra o escudo; nos outros, ataque pesado de 380.
    std::string planejar() override;

    // Executa o plano: trava (nao faz nada), quebra o escudo e bate 300, ou bate 380.
    std::string executarAcao(Jogador& aluno, Baralho& baralho) override;
};

// ======================= CHEFE 3 =========================
// Chefe 3 (2000 LP): rouba cafe e fica mais forte a cada vazamento.
class VazamentoDeMemoria : public Inimigo {
private:
    int vazamentos = 0;

    // Dano do ataque: 200 + 80 para cada vazamento ja feito.
    int danoDoAtaque() const;

public:
    // Construtor: nome e vida do chefe (repassados para Inimigo).
    VazamentoDeMemoria();

    // Os 2 desenhos do chefe (16x12). O Jogo troca o quadro a cada 0,4 s e
    // isso faz a animacao. static: os desenhos sao criados uma vez so.
    const std::vector<std::string>& getFigura(int quadro) const override;

    // Frase que aparece na tela de apresentacao do chefe.
    std::string getFalaEntrada() const override;

    // Cor do chefe (usada nas explosoes).
    Color getCorTema() const override;

protected:
    // Planeja: turno impar = vazamento (rouba cafe); turno par = ataque.
    std::string planejar() override;

    // Executa o plano: rouba 1 cafe do proximo turno, ou ataca com o dano acumulado.
    std::string executarAcao(Jogador& aluno, Baralho& baralho) override;
};

// ===================== CHEFE FINAL =======================
// Chefe final (2800 LP): pegadinhas na fase 1; na fase 2 o ataque cresce todo turno.
class ProvaFinal : public Inimigo {
private:
    bool fase2 = false;
    int ataqueDoTempo = 400;

    // Fase 2: copia o desenho trocando as cores (branco vira laranja...),
    // como se a prova estivesse pegando fogo.
    static std::vector<std::string> emChamas(std::vector<std::string> figura);

public:
    // Construtor: nome e vida do chefe (repassados para Inimigo).
    ProvaFinal();

    // Os 2 desenhos do chefe (16x12). O Jogo troca o quadro a cada 0,4 s e
    // isso faz a animacao. static: os desenhos sao criados uma vez so.
    // Na fase 2 devolve a versao "em chamas".
    const std::vector<std::string>& getFigura(int quadro) const override;

    // Frase que aparece na tela de apresentacao do chefe.
    std::string getFalaEntrada() const override;

    // Cor do chefe: branca na fase 1 e laranja na fase 2.
    Color getCorTema() const override;

protected:
    // Planeja: se a vida caiu pela metade, entra na fase 2 (e avisa o Jogo com um evento).
    // Fase 2 = ataque que cresce; fase 1 = pegadinha a cada 3 turnos ou ataque de 300.
    std::string planejar() override;

    // Executa o plano: na fase 2 ataca cada vez mais forte; na fase 1 coloca
    // 2 Avisos na pilha de compra ou faz um ataque de 300.
    std::string executarAcao(Jogador& aluno, Baralho& baralho) override;
};

// =========================================================
// Os 4 chefes em ordem. Devolve ponteiro para a BASE.
// =========================================================
const int TOTAL_ETAPAS = 4;

// Fabrica de chefes: devolve o chefe da etapa (0 a 3) como ponteiro para a
// classe base Inimigo. O resto do jogo nao precisa saber qual chefe e.
std::unique_ptr<Inimigo> criarChefe(int etapa);
