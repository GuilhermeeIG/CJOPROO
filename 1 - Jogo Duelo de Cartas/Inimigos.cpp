// =========================================================
// Inimigos.cpp: a classe Inimigo (regras comuns dos chefes) e os 4 chefes.
// Cada chefe tem: figura, fala, cor, planejar() (decide) e executarAcao() (ataca).
// =========================================================
#include "Inimigos.h"

// Em qual turno da luta estamos (1, 2, 3...). Os chefes usam para alternar ataques.
int Inimigo::getTurnoNaLuta() const { return turnoNaLuta; }

// Escolhe uma frase aleatoria da lista (para variar as mensagens).
const std::string& Inimigo::sortear(const std::vector<std::string>& frases) {
    return frases[GetRandomValue(0, (int)frases.size() - 1)];
}

// Ataque padrao de todo chefe: aplica a preguica, passa pelo escudo do aluno
// e monta a mensagem com o dano (ex.: "BUG: erro... -200 LP!").
std::string Inimigo::atacar(Jogador& aluno, int danoBase, const std::string& frase) {
    // Tira a preguica do dano, passa pelo escudo e monta a mensagem
    int dano = calcularDanoAtaque(danoBase);
    int escudoAntes = aluno.getEscudo();
    int sofrido = aluno.receberAtaque(dano);
    std::string mensagem = frase + "  -" + std::to_string(sofrido) + " LP";
    int bloqueado = escudoAntes - aluno.getEscudo();
    if (bloqueado > 0) mensagem += " (escudo bloqueou " + std::to_string(bloqueado) + ")";
    return mensagem + "!";
}

// Construtor: um Inimigo E um Jogador (heranca), entao so repassa nome e vida.
Inimigo::Inimigo(const std::string& nome, int lp) : Jogador(nome, lp) {}

// Devolve o que o chefe vai fazer (mostrado na caixa PROXIMA ACAO).
const Intencao& Inimigo::getIntencao() const { return intencao; }

// Chamado no comeco do turno do aluno: conta o turno e manda o chefe planejar.
// Devolve um evento especial (ex.: a Prova Final mudando de fase) ou "".
std::string Inimigo::iniciarTurno() {
    turnoNaLuta++;
    return planejar();
}

// Turno do chefe (metodo-modelo): as regras iguais para todos ficam aqui
// (dano da BIOS, atordoamento e fim do escudo) e a parte diferente de cada
// chefe fica no executarAcao(), que e virtual.
std::string Inimigo::jogarTurno(Jogador& aluno, Baralho& baralho) {
    std::string mensagem;
    // 1) A BIOS corrompida tira vida do chefe
    int danoBios = processarCorrupcao();
    if (danoBios > 0) mensagem += "BIOS corrompida: -" + std::to_string(danoBios) + " LP no chefe! ";
    if (!estaVivo()) return mensagem;

    // 2) Atordoado perde a vez; senao, faz a acao do chefe (virtual: cada um tem a sua)
    if (estaAtordoado()) {
        consumirAtordoamento();
        mensagem += getNome() + " esta ATORDOADO e perdeu a vez!";
    } else {
        mensagem += executarAcao(aluno, baralho);
    }
    aluno.zerarEscudo();  // escudo dura so ate o fim do turno do chefe
    return mensagem;
}

// =========================================================
// CHEFE 1: BUG DE COMPILACAO (1400 LP)
// Ideia: o erro de compilacao que todo aluno conhece. Fica 50 mais forte
// a cada ataque e, a cada 3 turnos, coloca uma carta inutil (Aviso) no seu baralho.
// =========================================================
// Construtor: nome e vida do chefe (repassados para Inimigo).
BugDeCompilacao::BugDeCompilacao() : Inimigo("BUG DE COMPILACAO", 1400) {}

// Os 2 desenhos do chefe (16x12). O Jogo troca o quadro a cada 0,4 s e
// isso faz a animacao. static: os desenhos sao criados uma vez so.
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

// Frase que aparece na tela de apresentacao do chefe.
std::string BugDeCompilacao::getFalaEntrada() const {
    return "erro: esperado ';' antes de '}'. Ninguem compila nada sem passar por mim!";
}

// Cor do chefe (usada nas explosoes).
Color BugDeCompilacao::getCorTema() const { return RED; }

// Planeja: a cada 3 turnos, o ataque com Aviso; nos outros, o ataque normal.
std::string BugDeCompilacao::planejar() {
    if (getTurnoNaLuta() % 3 == 0) intencao = {"AVISO!", 150, "ataca e poe 1 Aviso no seu descarte"};
    else intencao = {"ATAQUE", ataque, "fica +50 mais forte a cada ataque"};
    return "";
}

// Executa o plano: poe um Aviso no descarte, ou ataca e fica 50 mais forte.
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

// =========================================================
// CHEFE 2: FALHA DE SEGMENTACAO (1800 LP)
// Ideia: o programa que trava. Bate forte (380), mas as vezes trava e
// perde a vez. A cada 4 turnos destroi o seu escudo antes de bater.
// =========================================================
// Construtor: nome e vida do chefe (repassados para Inimigo).
FalhaDeSegmentacao::FalhaDeSegmentacao() : Inimigo("FALHA DE SEGMENTACAO", 1800) {}

// Os 2 desenhos do chefe (16x12). O Jogo troca o quadro a cada 0,4 s e
// isso faz a animacao. static: os desenhos sao criados uma vez so.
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

// Frase que aparece na tela de apresentacao do chefe.
std::string FalhaDeSegmentacao::getFalaEntrada() const {
    return "Falha de segmentacao (imagem do nucleo gravada). Eu bato muito forte... quando nao travo.";
}

// Cor do chefe (usada nas explosoes).
Color FalhaDeSegmentacao::getCorTema() const { return Pixel::ROXO; }

// Planeja: 30% de chance de travar (a partir do 2o turno); a cada 4 turnos
// quebra o escudo; nos outros, ataque pesado de 380.
std::string FalhaDeSegmentacao::planejar() {
    vaiTravar = getTurnoNaLuta() > 1 && GetRandomValue(1, 100) <= 30;
    if (vaiTravar) intencao = {"VAI TRAVAR", 0, "o programa travou: perde a vez"};
    else if (getTurnoNaLuta() % 4 == 0) intencao = {"ACESSO INVALIDO", 300, "destroi o seu escudo antes de bater"};
    else intencao = {"ATAQUE", 380, "ponteiro nulo: ataque pesado"};
    return "";
}

// Executa o plano: trava (nao faz nada), quebra o escudo e bate 300, ou bate 380.
std::string FalhaDeSegmentacao::executarAcao(Jogador& aluno, Baralho& baralho) {
    (void)baralho;
    if (vaiTravar) return "FALHA: falha de segmentacao... o chefe travou e perdeu a vez!";
    if (getTurnoNaLuta() % 4 == 0) {
        aluno.zerarEscudo();
        return atacar(aluno, 300, "FALHA: acesso invalido a memoria! Escudo destruido");
    }
    return atacar(aluno, 380, "FALHA: *ptr = NULL;");
}

// Dano do ataque: 200 + 80 para cada vazamento ja feito.
int VazamentoDeMemoria::danoDoAtaque() const { return 200 + 80 * vazamentos; }

// =========================================================
// CHEFE 3: VAZAMENTO DE MEMORIA (2000 LP)
// Ideia: memoria que nunca e liberada (new sem delete). Nos turnos impares
// rouba 1 cafe do seu proximo turno, e cada vazamento deixa o ataque 80 mais forte.
// =========================================================
// Construtor: nome e vida do chefe (repassados para Inimigo).
VazamentoDeMemoria::VazamentoDeMemoria() : Inimigo("VAZAMENTO DE MEMORIA", 2000) {}

// Os 2 desenhos do chefe (16x12). O Jogo troca o quadro a cada 0,4 s e
// isso faz a animacao. static: os desenhos sao criados uma vez so.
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

// Frase que aparece na tela de apresentacao do chefe.
std::string VazamentoDeMemoria::getFalaEntrada() const {
    return "new int[1000000]; // e o delete?? Eu cresco a cada turno e roubo o seu cafe!";
}

// Cor do chefe (usada nas explosoes).
Color VazamentoDeMemoria::getCorTema() const { return Pixel::AZUL; }

// Planeja: turno impar = vazamento (rouba cafe); turno par = ataque.
std::string VazamentoDeMemoria::planejar() {
    if (getTurnoNaLuta() % 2 == 1) intencao = {"VAZAMENTO", 150, "rouba 1 cafe do seu proximo turno"};
    else intencao = {"ATAQUE", danoDoAtaque(), "+80 de dano por vazamento"};
    return "";
}

// Executa o plano: rouba 1 cafe do proximo turno, ou ataca com o dano acumulado.
std::string VazamentoDeMemoria::executarAcao(Jogador& aluno, Baralho& baralho) {
    (void)baralho;
    if (getTurnoNaLuta() % 2 == 1) {
        vazamentos++;
        aluno.bloquearCafe(1);
        return atacar(aluno, 150, "VAZAMENTO: new sem delete!") + " Voce vai ter 1 cafe a menos.";
    }
    return atacar(aluno, danoDoAtaque(), "VAZAMENTO: a memoria estourou!");
}

// Fase 2: copia o desenho trocando as cores (branco vira laranja...),
// como se a prova estivesse pegando fogo.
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

// =========================================================
// CHEFE FINAL: A PROVA FINAL (2800 LP)
// Ideia: o ultimo desafio. Na fase 1 ataca e coloca Avisos (pegadinhas) no baralho.
// Com metade da vida entra na FASE 2: muda de cor e o ataque cresce 50 a cada turno.
// =========================================================
// Construtor: nome e vida do chefe (repassados para Inimigo).
ProvaFinal::ProvaFinal() : Inimigo("A PROVA FINAL", 2800) {}

// Os 2 desenhos do chefe (16x12). O Jogo troca o quadro a cada 0,4 s e
// isso faz a animacao. static: os desenhos sao criados uma vez so.
// Na fase 2 devolve a versao "em chamas".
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

// Frase que aparece na tela de apresentacao do chefe.
std::string ProvaFinal::getFalaEntrada() const {
    return "Eu sou a Prova Final: 10 questoes, sem consulta e sem cola. Boa sorte!";
}

// Cor do chefe: branca na fase 1 e laranja na fase 2.
Color ProvaFinal::getCorTema() const { return fase2 ? ORANGE : Pixel::BORDA; }

// Planeja: se a vida caiu pela metade, entra na fase 2 (e avisa o Jogo com um evento).
// Fase 2 = ataque que cresce; fase 1 = pegadinha a cada 3 turnos ou ataque de 300.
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

// Executa o plano: na fase 2 ataca cada vez mais forte; na fase 1 coloca
// 2 Avisos na pilha de compra ou faz um ataque de 300.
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

// Fabrica de chefes: devolve o chefe da etapa (0 a 3) como ponteiro para a
// classe base Inimigo. O resto do jogo nao precisa saber qual chefe e.
std::unique_ptr<Inimigo> criarChefe(int etapa) {
    switch (etapa) {
        case 0:  return std::make_unique<BugDeCompilacao>();
        case 1:  return std::make_unique<FalhaDeSegmentacao>();
        case 2:  return std::make_unique<VazamentoDeMemoria>();
        default: return std::make_unique<ProvaFinal>();
    }
}
