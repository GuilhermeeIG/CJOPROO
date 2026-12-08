#include "Inimigos.h"

int Inimigo::getTurnoNaLuta() const { return turnoNaLuta; }

const std::string& Inimigo::sortear(const std::vector<std::string>& frases) {
    return frases[GetRandomValue(0, (int)frases.size() - 1)];
}

// Ataque padrao: aplica preguica, escudo do aluno, e monta o texto da mensagem
std::string Inimigo::atacar(Jogador& aluno, int danoBase, const std::string& frase) {
    int dano = calcularDanoAtaque(danoBase);
    int escudoAntes = aluno.getEscudo();
    int sofrido = aluno.receberAtaque(dano);
    std::string mensagem = frase + "  -" + std::to_string(sofrido) + " LP";
    int bloqueado = escudoAntes - aluno.getEscudo();
    if (bloqueado > 0) mensagem += " (escudo bloqueou " + std::to_string(bloqueado) + ")";
    return mensagem + "!";
}

Inimigo::Inimigo(const std::string& nome, int lp) : Jogador(nome, lp) {}

const Intencao& Inimigo::getIntencao() const { return intencao; }

// Comeco do turno do aluno: o chefe decide (e mostra) o que vai fazer.
// Retorna um evento especial (ex.: mudanca de fase) ou "".
std::string Inimigo::iniciarTurno() {
    turnoNaLuta++;
    return planejar();
}

// Metodo-modelo: as regras comuns ficam aqui (BIOS, atordoamento)
// e so a parte especifica de cada chefe e virtual (executarAcao).
std::string Inimigo::jogarTurno(Jogador& aluno, Baralho& baralho) {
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

BugDeCompilacao::BugDeCompilacao() : Inimigo("BUG DE COMPILACAO", 1400) {}

const std::vector<std::string>& BugDeCompilacao::getFigura(int quadro) const {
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

std::string BugDeCompilacao::getFalaEntrada() const {
    return "erro: esperado ';' antes de '}'. Ninguem compila nada sem passar por mim!";
}

Color BugDeCompilacao::getCorTema() const { return RED; }

std::string BugDeCompilacao::planejar() {
    if (getTurnoNaLuta() % 3 == 0) intencao = {"AVISO!", 150, "ataca e poe 1 Aviso no seu descarte"};
    else intencao = {"ATAQUE", ataque, "fica +50 mais forte a cada ataque"};
    return "";
}

std::string BugDeCompilacao::executarAcao(Jogador& aluno, Baralho& baralho) {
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

FalhaDeSegmentacao::FalhaDeSegmentacao() : Inimigo("FALHA DE SEGMENTACAO", 1800) {}

const std::vector<std::string>& FalhaDeSegmentacao::getFigura(int quadro) const {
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

std::string FalhaDeSegmentacao::getFalaEntrada() const {
    return "Falha de segmentacao (imagem do nucleo gravada). Eu bato muito forte... quando nao travo.";
}

Color FalhaDeSegmentacao::getCorTema() const { return Pixel::ROXO; }

std::string FalhaDeSegmentacao::planejar() {
    vaiTravar = getTurnoNaLuta() > 1 && GetRandomValue(1, 100) <= 30;
    if (vaiTravar) intencao = {"VAI TRAVAR", 0, "o programa travou: perde a vez"};
    else if (getTurnoNaLuta() % 4 == 0) intencao = {"ACESSO INVALIDO", 300, "destroi o seu escudo antes de bater"};
    else intencao = {"ATAQUE", 380, "ponteiro nulo: ataque pesado"};
    return "";
}

std::string FalhaDeSegmentacao::executarAcao(Jogador& aluno, Baralho& baralho) {
    (void)baralho;
    if (vaiTravar) return "FALHA: falha de segmentacao... o chefe travou e perdeu a vez!";
    if (getTurnoNaLuta() % 4 == 0) {
        aluno.zerarEscudo();
        return atacar(aluno, 300, "FALHA: acesso invalido a memoria! Escudo destruido");
    }
    return atacar(aluno, 380, "FALHA: *ptr = NULL;");
}

int VazamentoDeMemoria::danoDoAtaque() const { return 200 + 80 * vazamentos; }

VazamentoDeMemoria::VazamentoDeMemoria() : Inimigo("VAZAMENTO DE MEMORIA", 2000) {}

const std::vector<std::string>& VazamentoDeMemoria::getFigura(int quadro) const {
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

std::string VazamentoDeMemoria::getFalaEntrada() const {
    return "new int[1000000]; // e o delete?? Eu cresco a cada turno e roubo o seu cafe!";
}

Color VazamentoDeMemoria::getCorTema() const { return Pixel::AZUL; }

std::string VazamentoDeMemoria::planejar() {
    if (getTurnoNaLuta() % 2 == 1) intencao = {"VAZAMENTO", 150, "rouba 1 cafe do seu proximo turno"};
    else intencao = {"ATAQUE", danoDoAtaque(), "+80 de dano por vazamento"};
    return "";
}

std::string VazamentoDeMemoria::executarAcao(Jogador& aluno, Baralho& baralho) {
    (void)baralho;
    if (getTurnoNaLuta() % 2 == 1) {
        vazamentos++;
        aluno.bloquearCafe(1);
        return atacar(aluno, 150, "VAZAMENTO: new sem delete!") + " Voce vai ter 1 cafe a menos.";
    }
    return atacar(aluno, danoDoAtaque(), "VAZAMENTO: a memoria estourou!");
}

// Fase 2: a folha da prova "pega fogo" (troca as cores da figura)
std::vector<std::string> ProvaFinal::emChamas(std::vector<std::string> figura) {
    for (auto& linha : figura) {
        for (char& c : linha) {
            if (c == 'W') c = 'O';
            else if (c == 'L') c = 'R';
            else if (c == 'R') c = 'Y';
        }
    }
    return figura;
}

ProvaFinal::ProvaFinal() : Inimigo("A PROVA FINAL", 2800) {}

const std::vector<std::string>& ProvaFinal::getFigura(int quadro) const {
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

std::string ProvaFinal::getFalaEntrada() const {
    return "Eu sou a Prova Final: 10 questoes, sem consulta e sem cola. Boa sorte!";
}

Color ProvaFinal::getCorTema() const { return fase2 ? ORANGE : Pixel::BORDA; }

std::string ProvaFinal::planejar() {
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

std::string ProvaFinal::executarAcao(Jogador& aluno, Baralho& baralho) {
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

std::unique_ptr<Inimigo> criarChefe(int etapa) {
    switch (etapa) {
        case 0:  return std::make_unique<BugDeCompilacao>();
        case 1:  return std::make_unique<FalhaDeSegmentacao>();
        case 2:  return std::make_unique<VazamentoDeMemoria>();
        default: return std::make_unique<ProvaFinal>();
    }
}
