#pragma once

#include <raylib.h>

#include <memory>
#include <string>
#include <vector>

#include "Baralho.hpp"
#include "Cartas.hpp"
#include "Jogador.hpp"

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

    int getTurnoNaLuta() const { return turnoNaLuta; }

    static const std::string& sortear(const std::vector<std::string>& frases) {
        return frases[GetRandomValue(0, (int)frases.size() - 1)];
    }

    // Ataque padrao: aplica preguica, escudo do aluno, e monta o texto da mensagem
    std::string atacar(Jogador& aluno, int danoBase, const std::string& frase) {
        int dano = calcularDanoAtaque(danoBase);
        int escudoAntes = aluno.getEscudo();
        int sofrido = aluno.receberAtaque(dano);
        std::string mensagem = frase + "  -" + std::to_string(sofrido) + " LP";
        int bloqueado = escudoAntes - aluno.getEscudo();
        if (bloqueado > 0) mensagem += " (escudo bloqueou " + std::to_string(bloqueado) + ")";
        return mensagem + "!";
    }

    // ===== POLIMORFISMO: cada chefe DEVE implementar =====
    virtual std::string planejar() = 0;                                      // define a intencao
    virtual std::string executarAcao(Jogador& aluno, Baralho& baralho) = 0;  // faz a acao

public:
    Inimigo(const std::string& nome, int lp) : Jogador(nome, lp) {}
    ~Inimigo() override = default;

    virtual const std::vector<std::string>& getFigura(int quadro) const = 0;
    virtual std::string getFalaEntrada() const = 0;
    virtual Color getCorTema() const = 0;

    const Intencao& getIntencao() const { return intencao; }

    // Comeco do turno do aluno: o chefe decide (e mostra) o que vai fazer.
    // Retorna um evento especial (ex.: mudanca de fase) ou "".
    std::string iniciarTurno() {
        turnoNaLuta++;
        return planejar();
    }

    // Metodo-modelo: as regras comuns ficam aqui (BIOS, atordoamento)
    // e so a parte especifica de cada chefe e virtual (executarAcao).
    std::string jogarTurno(Jogador& aluno, Baralho& baralho) {
        std::string mensagem;
        int danoBios = processarCorrupcao();
        if (danoBios > 0) mensagem += "BIOS corrompida: -" + std::to_string(danoBios) + " LP no chefe! ";
        if (!estaVivo()) return mensagem;

        if (estaAtordoado()) {
            consumirAtordoamento();
            mensagem += getNome() + " esta ATORDOADO e perdeu a vez!";
        } else {
            mensagem += executarAcao(aluno, baralho);
        }
        aluno.zerarEscudo();  // escudo dura so ate o fim do turno do chefe
        return mensagem;
    }
};

// ======================= CHEFE 1 =========================
class BugDeCompilacao : public Inimigo {
private:
    int ataque = 200;

public:
    BugDeCompilacao() : Inimigo("BUG DE COMPILACAO", 1400) {}

    const std::vector<std::string>& getFigura(int quadro) const override {
        static const std::vector<std::string> a = {
            "...K........K...",
            "....K......K....",
            ".....KKKKKK.....",
            "....KrrrrrrK....",
            "...KRRRRRRRRK...",
            "K.KRWWRRRRWWRK.K",
            ".KRRWKRRRRKWRRK.",
            "..KRRRRRRRRRRK..",
            "KKKRRrRRRRrRRKKK",
            "..KRRRrrrrRRRK..",
            ".K.KRRRRRRRRK.K.",
            "K...KKKKKKKK...K",
        };
        static const std::vector<std::string> b = {
            "....K......K....",
            "...K........K...",
            ".....KKKKKK.....",
            "....KrrrrrrK....",
            "...KRRRRRRRRK...",
            ".KKRWWRRRRWWRKK.",
            ".KRRWKRRRRKWRRK.",
            "..KRRRRRRRRRRK..",
            ".KKRRrRRRRrRRKK.",
            "K.KRRRrrrrRRRK.K",
            "..KKRRRRRRRRKK..",
            ".K..KKKKKKKK..K.",
        };
        return quadro % 2 == 0 ? a : b;
    }

    std::string getFalaEntrada() const override {
        return "erro: esperado ';' antes de '}'. Ninguem compila nada sem passar por mim!";
    }
    Color getCorTema() const override { return RED; }

protected:
    std::string planejar() override {
        if (getTurnoNaLuta() % 3 == 0) intencao = {"AVISO!", 150, "ataca e poe 1 Aviso no seu descarte"};
        else intencao = {"ATAQUE", ataque, "fica +50 mais forte a cada ataque"};
        return "";
    }

    std::string executarAcao(Jogador& aluno, Baralho& baralho) override {
        if (getTurnoNaLuta() % 3 == 0) {
            baralho.adicionarAoDescarte(std::make_unique<Aviso>());
            return atacar(aluno, 150, "BUG: aviso: variavel 'nota' nao usada") + " +1 Aviso no descarte.";
        }
        static const std::vector<std::string> frases = {
            "erro: esperado ';' antes de '}'",
            "referencia indefinida para 'main'",
            "erro: 'cout' nao foi declarado neste escopo",
            "erro: nenhuma funcao combina com a chamada",
        };
        std::string mensagem = atacar(aluno, ataque, "BUG: " + sortear(frases));
        ataque += 50;
        return mensagem;
    }
};

// ======================= CHEFE 2 =========================
class FalhaDeSegmentacao : public Inimigo {
private:
    bool vaiTravar = false;

public:
    FalhaDeSegmentacao() : Inimigo("FALHA DE SEGMENTACAO", 1800) {}

    const std::vector<std::string>& getFigura(int quadro) const override {
        static const std::vector<std::string> a = {
            "................",
            "..PPPPPPPPPPPP..",
            ".PDDDDDDDDDDDDP.",
            ".PDWWDDDDDDWWDP.",
            ".PDWKDDDDDDKWDP.",
            ".PDDDDDYDDDDDDP.",
            ".PDDDDYDDDDDDDP.",
            ".PDDDDDYYDDDDDP.",
            ".PDDKKKKKKKKDDP.",
            ".PDDDDDDDYDDDDP.",
            "..PPPPPPPPPPPP..",
            "..L.L.L..L.L.L..",
        };
        static const std::vector<std::string> b = {
            "................",
            "..PPPPPPPPPPPP..",
            ".PDDDDDDDDDDDDP.",
            ".PDDDDDDDDDDDDP.",
            ".PDWWDDDDDDWWDP.",
            ".PDDDDDYDDDDDDP.",
            ".PDDDDYDDDDDDDP.",
            ".PDDDDDYYDDDDDP.",
            ".PDDKKKKKKKKDDP.",
            ".PDDDDDDDYDDDDP.",
            "..PPPPPPPPPPPP..",
            ".L.L.L....L.L.L.",
        };
        return quadro % 2 == 0 ? a : b;
    }

    std::string getFalaEntrada() const override {
        return "Falha de segmentacao (imagem do nucleo gravada). Eu bato muito forte... quando nao travo.";
    }
    Color getCorTema() const override { return Pixel::ROXO; }

protected:
    std::string planejar() override {
        vaiTravar = getTurnoNaLuta() > 1 && GetRandomValue(1, 100) <= 30;
        if (vaiTravar) intencao = {"VAI TRAVAR", 0, "o programa travou: perde a vez"};
        else if (getTurnoNaLuta() % 4 == 0) intencao = {"ACESSO INVALIDO", 300, "destroi o seu escudo antes de bater"};
        else intencao = {"ATAQUE", 380, "ponteiro nulo: ataque pesado"};
        return "";
    }

    std::string executarAcao(Jogador& aluno, Baralho& baralho) override {
        (void)baralho;
        if (vaiTravar) return "FALHA: falha de segmentacao... o chefe travou e perdeu a vez!";
        if (getTurnoNaLuta() % 4 == 0) {
            aluno.zerarEscudo();
            return atacar(aluno, 300, "FALHA: acesso invalido a memoria! Escudo destruido");
        }
        return atacar(aluno, 380, "FALHA: *ptr = NULL;");
    }
};

// ======================= CHEFE 3 =========================
class VazamentoDeMemoria : public Inimigo {
private:
    int vazamentos = 0;
    int danoDoAtaque() const { return 200 + 80 * vazamentos; }

public:
    VazamentoDeMemoria() : Inimigo("VAZAMENTO DE MEMORIA", 2000) {}

    const std::vector<std::string>& getFigura(int quadro) const override {
        static const std::vector<std::string> a = {
            "......BBBB......",
            "....BBBBBBBB....",
            "...BBBBBBBBBB...",
            "..BBWWBBBBWWBB..",
            "..BBWKBBBBWKBB..",
            ".BBBBBBBBBBBBBB.",
            ".BBBBBKKKKBBBBB.",
            "BBBBBBBBBBBBBBBB",
            "BBbBBBBbBBBBBbBB",
            "B.bBB..b..BB.b.B",
            "..b....b.....b..",
            "..b..........b..",
        };
        static const std::vector<std::string> b = {
            "......BBBB......",
            "....BBBBBBBB....",
            "...BBBBBBBBBB...",
            "..BBWWBBBBWWBB..",
            "..BBKWBBBBKWBB..",
            ".BBBBBBBBBBBBBB.",
            ".BBBBBKKKKBBBBB.",
            "BBBBBBBBBBBBBBBB",
            "BBbBBBBbBBBBBbBB",
            "B.bBB.b...BB.b.B",
            "..b...b......b..",
            "......b.......b.",
        };
        return quadro % 2 == 0 ? a : b;
    }

    std::string getFalaEntrada() const override {
        return "new int[1000000]; // e o delete?? Eu cresco a cada turno e roubo o seu cafe!";
    }
    Color getCorTema() const override { return Pixel::AZUL; }

protected:
    std::string planejar() override {
        if (getTurnoNaLuta() % 2 == 1) intencao = {"VAZAMENTO", 150, "rouba 1 cafe do seu proximo turno"};
        else intencao = {"ATAQUE", danoDoAtaque(), "+80 de dano por vazamento"};
        return "";
    }

    std::string executarAcao(Jogador& aluno, Baralho& baralho) override {
        (void)baralho;
        if (getTurnoNaLuta() % 2 == 1) {
            vazamentos++;
            aluno.bloquearCafe(1);
            return atacar(aluno, 150, "VAZAMENTO: new sem delete!") + " Voce vai ter 1 cafe a menos.";
        }
        return atacar(aluno, danoDoAtaque(), "VAZAMENTO: a memoria estourou!");
    }
};

// ===================== CHEFE FINAL =======================
class ProvaFinal : public Inimigo {
private:
    bool fase2 = false;
    int ataqueDoTempo = 400;

    // Fase 2: a folha da prova "pega fogo" (troca as cores da figura)
    static std::vector<std::string> emChamas(std::vector<std::string> figura) {
        for (auto& linha : figura) {
            for (char& c : linha) {
                if (c == 'W') c = 'O';
                else if (c == 'L') c = 'R';
                else if (c == 'R') c = 'Y';
            }
        }
        return figura;
    }

public:
    ProvaFinal() : Inimigo("A PROVA FINAL", 2800) {}

    const std::vector<std::string>& getFigura(int quadro) const override {
        static const std::vector<std::string> a = {
            "..WWWWWWWWWW....",
            "..WLLLLLLLLWW...",
            "..WWWWWWWWWWWW..",
            "..WLLLLLLLLLLW..",
            "..WWRKWWWWKRWW..",
            "..WWKKWWWWKKWW..",
            "..WLLLLLLLLLLW..",
            "..WWWWKKKKWWWW..",
            "..WLLLLLLLLLLW..",
            "..WWWWWWWWWWWW..",
            "..WLLLLLLLLLLW..",
            "..WWWWWWWWWWWW..",
        };
        static const std::vector<std::string> b = {
            "..WWWWWWWWWW....",
            "..WLLLLLLLLWW...",
            "..WWWWWWWWWWWW..",
            "..WLLLLLLLLLLW..",
            "..WWRKWWWWKRWW..",
            "..WWKKWWWWKKWW..",
            "..WLLLLLLLLLLW..",
            "..WWWKKKKKKWWW..",
            "..WLLLLLLLLLLW..",
            "..WWWWWWWWWWWW..",
            "..WLLLLLLLLLLW..",
            "..WWWWWWWWWWWW..",
        };
        static const std::vector<std::string> fogoA = emChamas(a);
        static const std::vector<std::string> fogoB = emChamas(b);
        if (fase2) return quadro % 2 == 0 ? fogoA : fogoB;
        return quadro % 2 == 0 ? a : b;
    }

    std::string getFalaEntrada() const override {
        return "Eu sou a Prova Final: 10 questoes, sem consulta e sem cola. Boa sorte!";
    }
    Color getCorTema() const override { return fase2 ? ORANGE : Pixel::BORDA; }

protected:
    std::string planejar() override {
        std::string evento;
        if (!fase2 && getLP() * 2 <= getLPMaximo()) {
            fase2 = true;
            evento = "A PROVA FINAL entrou na FASE 2: TEMPO ACABANDO! Os ataques vao crescer a cada turno!";
        }
        if (fase2) intencao = {"TEMPO ACABANDO", ataqueDoTempo, "+50 de dano a cada turno"};
        else if (getTurnoNaLuta() % 3 == 0) intencao = {"PEGADINHA", 100, "poe 2 Avisos na sua pilha de compra"};
        else intencao = {"ATAQUE", 300, "questao dificil!"};
        return evento;
    }

    std::string executarAcao(Jogador& aluno, Baralho& baralho) override {
        if (fase2) {
            std::string mensagem = atacar(aluno, ataqueDoTempo, "PROVA: faltam 5 minutos!");
            ataqueDoTempo += 50;
            return mensagem;
        }
        if (getTurnoNaLuta() % 3 == 0) {
            baralho.adicionarNaCompra(std::make_unique<Aviso>());
            baralho.adicionarNaCompra(std::make_unique<Aviso>());
            return atacar(aluno, 100, "PROVA: questao com pegadinha!") + " +2 Avisos no baralho.";
        }
        static const std::vector<std::string> frases = {
            "PROVA: a questao 7 vale 3 pontos!",
            "PROVA: so pode usar caneta azul!",
            "PROVA: essa materia nao caiu no simulado!",
        };
        return atacar(aluno, 300, sortear(frases));
    }
};

// =========================================================
// Os 4 chefes em ordem. Devolve ponteiro para a BASE.
// =========================================================
const int TOTAL_ETAPAS = 4;

inline std::unique_ptr<Inimigo> criarChefe(int etapa) {
    switch (etapa) {
        case 0:  return std::make_unique<BugDeCompilacao>();
        case 1:  return std::make_unique<FalhaDeSegmentacao>();
        case 2:  return std::make_unique<VazamentoDeMemoria>();
        default: return std::make_unique<ProvaFinal>();
    }
}
