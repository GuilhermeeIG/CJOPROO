// =========================================================
// Cartas.cpp: as 16 cartas do jogo e o Aviso.
// Cada carta tem 3 partes: construtor (dados), getIcone (desenho) e
// aplicarEfeito (o que ela faz). No fim, as fabricas criarCarta e criarBaralhoInicial.
// =========================================================
#include "Cartas.h"

// =========================================================
// CARTA: Furia do 1%  (Prof. Manzano, custa 2 cafes)
// Ideia: so os 1% programadores "cortam o zero": ataque direto e forte.
// Efeito: 400 de dano no chefe.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfManzano), que completa o resto (ATQ/DEF e cor).
FuriaDo1Porcento::FuriaDo1Porcento()
    : ProfManzano("Furia do 1%", "ATAQUE",
                  "So os 1% programadores cortam o zero. Causa 400 de dano no chefe.", 2) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& FuriaDo1Porcento::getIcone() const {
    static const std::vector<std::string> arte = {
        "....R.....",
        "...RR.....",
        "...RRR..R.",
        "..RRYRR.R.",
        ".RRRYYRRR.",
        ".RRYYYYRR.",
        "RRYYWWYYRR",
        "RRYWWWWYRR",
        ".RYYWWYYR.",
        "..RRRRRR..",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): 400 de dano no chefe.
// Devolve a mensagem que aparece na tela.
std::string FuriaDo1Porcento::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-400);
    return TextFormat("Manzano usou FURIA DO 1%%! %d de dano no chefe!", dano);
}

// =========================================================
// CARTA: Zero Cortado  (Prof. Manzano, custa 1 cafe)
// Ideia: ataque barato que vira combo: com o chefe atordoado, o dano dobra.
// Efeito: 150 de dano, ou 300 se o chefe estiver atordoado.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfManzano), que completa o resto (ATQ/DEF e cor).
ZeroCortado::ZeroCortado()
    : ProfManzano("Zero Cortado", "ATAQUE",
                  "Causa 150 de dano. Se o chefe estiver ATORDOADO, causa o dobro (300).", 1) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& ZeroCortado::getIcone() const {
    static const std::vector<std::string> arte = {
        "...WWWW..R",
        "..WWWWWWR.",
        "..WW..WR..",
        "..WW..RW..",
        "..WW.RWW..",
        "..WWR.WW..",
        "..WR..WW..",
        "..RW..WW..",
        ".RWWWWWW..",
        "R..WWWW...",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): 150 de dano, ou 300 se o chefe estiver atordoado.
// Devolve a mensagem que aparece na tela.
std::string ZeroCortado::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    bool combo = inimigo.estaAtordoado();
    int dano = -inimigo.alterarLP(combo ? -300 : -150);
    if (combo) return TextFormat("COMBO! Zero Cortado no chefe atordoado: %d de dano!", dano);
    return TextFormat("Manzano cortou o zero! %d de dano no chefe.", dano);
}

// =========================================================
// CARTA: Codigo Purista  (Prof. Manzano, custa 3 cafes)
// Ideia: C++ puro, sem biblioteca: o ataque mais forte, mas cansa o aluno.
// Efeito: 700 de dano no chefe e o aluno perde 150 de vida.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfManzano), que completa o resto (ATQ/DEF e cor).
CodigoPurista::CodigoPurista()
    : ProfManzano("Codigo Purista", "ATAQUE+",
                  "C++ puro, sem biblioteca nenhuma! 700 de dano no chefe, "
                  "mas o aluno perde 150 LP de estresse.", 3) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& CodigoPurista::getIcone() const {
    static const std::vector<std::string> arte = {
        "LLLLLLLLLL",
        "LRLYLGLLLL",
        "LLLLLLLLLL",
        "LKKKKKKKKL",
        "LKGKKKKKKL",
        "LKKGKKKKKL",
        "LKGKKGGGKL",
        "LKKKKKKKKL",
        "LKKKKKKKKL",
        "LLLLLLLLLL",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): 700 de dano no chefe e o aluno perde 150 de vida.
// Devolve a mensagem que aparece na tela.
std::string CodigoPurista::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    int dano = -inimigo.alterarLP(-700);
    int estresse = -aluno.alterarLP(-150);
    return TextFormat("CODIGO PURISTA! %d de dano no chefe... e -%d LP de estresse no aluno.", dano, estresse);
}

// =========================================================
// CARTA: Labia Infinita  (Prof. Avelino, custa 2 cafes)
// Ideia: uma historia que nunca acaba: o chefe fica ouvindo e perde a vez.
// Efeito: atordoa o chefe por 1 turno.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfAvelino), que completa o resto (ATQ/DEF e cor).
LabiaInfinita::LabiaInfinita()
    : ProfAvelino("Labia Infinita", "CONTROLE",
                  "Uma historia que nunca acaba. O chefe fica ATORDOADO e perde o proximo ataque.", 2) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& LabiaInfinita::getIcone() const {
    static const std::vector<std::string> arte = {
        ".OOOOOOOO.",
        "OWWWWWWWWO",
        "OWKKWWKKWO",
        "OKWWKKWWKO",
        "OWKKWWKKWO",
        "OWWWWWWWWO",
        ".OOOWOOOO.",
        "...OWO....",
        "...OO.....",
        "...O......",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): atordoa o chefe por 1 turno.
// Devolve a mensagem que aparece na tela.
std::string LabiaInfinita::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    inimigo.atordoar(1);
    return "Avelino ativou LABIA INFINITA! O chefe ficou ATORDOADO!";
}

// =========================================================
// CARTA: Historia Longa  (Prof. Avelino, custa 1 cafe)
// Ideia: a historia da sono no chefe: ele ataca mais fraco.
// Efeito: 150 de dano e o proximo ataque do chefe perde 150 (preguica).
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfAvelino), que completa o resto (ATQ/DEF e cor).
HistoriaLonga::HistoriaLonga()
    : ProfAvelino("Historia Longa", "CONTROLE",
                  "Causa 150 de dano e o chefe fica com PREGUICA: proximo ataque dele cai 150.", 1) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& HistoriaLonga::getIcone() const {
    static const std::vector<std::string> arte = {
        ".OOOOOOOO.",
        "OWWWWWWWWO",
        "OWWWWWWWWO",
        "OWWKWKWKWO",
        "OWWWWWWWWO",
        "OWWWWWWWWO",
        ".OOOWOOOO.",
        "...OWO....",
        "...OO.....",
        "...O......",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): 150 de dano e o proximo ataque do chefe perde 150 (preguica).
// Devolve a mensagem que aparece na tela.
std::string HistoriaLonga::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-150);
    inimigo.aplicarPreguica(150);
    return TextFormat("Avelino contou uma historia longa... %d de dano e o chefe ficou com PREGUICA!", dano);
}

// =========================================================
// CARTA: Causo de Engenharia  (Prof. Avelino, custa 1 cafe)
// Ideia: todo causo ensina algo: mais opcoes na mao.
// Efeito: compra 2 cartas.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfAvelino), que completa o resto (ATQ/DEF e cor).
CausoDeEngenharia::CausoDeEngenharia()
    : ProfAvelino("Causo de Engenharia", "SUPORTE",
                  "Todo causo do Avelino ensina alguma coisa. Compre 2 cartas.", 1) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& CausoDeEngenharia::getIcone() const {
    static const std::vector<std::string> arte = {
        "..........",
        ".WWW..WWW.",
        "OWKKOOKKWO",
        "OWWWOOWWWO",
        "OWKKOOKKWO",
        "OWWWOOWWWO",
        "OWKWOOKKWO",
        "OWWWOOWWWO",
        "OOOOOOOOOO",
        "..........",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): compra 2 cartas.
// Devolve a mensagem que aparece na tela.
std::string CausoDeEngenharia::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)inimigo;
    aluno.pedirCompras(2);
    return "Avelino contou um causo de engenharia! Voce comprou 2 cartas.";
}

// =========================================================
// CARTA: Invasao do S.O.  (Prof. Josivan, custa 2 cafes)
// Ideia: Josivan invade o sistema do chefe: dano que continua nos proximos turnos.
// Efeito: 100 de dano agora e BIOS corrompida: 150 por turno durante 3 turnos.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfJosivan), que completa o resto (ATQ/DEF e cor).
InvasaoDoSO::InvasaoDoSO()
    : ProfJosivan("Invasao do S.O.", "CONTINUO",
                  "Josivan invade o sistema e danifica a BIOS: 100 de dano agora "
                  "e 150 por turno durante 3 turnos.", 2) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& InvasaoDoSO::getIcone() const {
    static const std::vector<std::string> arte = {
        ".L.L..L.L.",
        "DDDDDDDDDD",
        "LDBBBBBBDL",
        "DDBRBBRBDD",
        "LDBBBBBBDL",
        "DDBRRRRBDD",
        "LDBBBBBBDL",
        "DDDDDDDDDD",
        ".L.L..L.L.",
        "..........",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): 100 de dano agora e BIOS corrompida: 150 por turno durante 3 turnos.
// Devolve a mensagem que aparece na tela.
std::string InvasaoDoSO::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-100);
    inimigo.aplicarCorrupcao(150, 3);
    return TextFormat("Josivan invadiu o S.O.! %d de dano e a BIOS do chefe foi CORROMPIDA!", dano);
}

// =========================================================
// CARTA: DDoS Silencioso  (Prof. Josivan, custa 2 cafes)
// Ideia: ataque pela rede que ainda rouba vida para o aluno.
// Efeito: 300 de dano no chefe e cura 100 do aluno.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfJosivan), que completa o resto (ATQ/DEF e cor).
DDoSSilencioso::DDoSSilencioso()
    : ProfJosivan("DDoS Silencioso", "ATAQUE",
                  "Rouba dados pela rede: 300 de dano no chefe e cura 100 LP do aluno.", 2) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& DDoSSilencioso::getIcone() const {
    static const std::vector<std::string> arte = {
        "...BBBB...",
        "..BBBBBB..",
        ".BBBBBBBB.",
        ".BWWBBWWB.",
        ".BWKBBWKB.",
        ".BBBBBBBB.",
        ".BBBbbBBB.",
        ".BBBBBBBB.",
        ".BBBBBBBB.",
        ".BB.BB.BB.",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): 300 de dano no chefe e cura 100 do aluno.
// Devolve a mensagem que aparece na tela.
std::string DDoSSilencioso::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    int dano = -inimigo.alterarLP(-300);
    int cura = aluno.alterarLP(100);
    return TextFormat("Josivan lancou um DDoS! %d de dano no chefe e +%d LP pro aluno!", dano, cura);
}

// =========================================================
// CARTA: Matar Processo  (Prof. Josivan, custa 1 cafe)
// Ideia: mata o processo do chefe: ataque simples e barato.
// Efeito: 200 de dano no chefe.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfJosivan), que completa o resto (ATQ/DEF e cor).
MatarProcesso::MatarProcesso()
    : ProfJosivan("Matar Processo", "ATAQUE",
                  "Mata o processo do chefe sem do nem piedade. 200 de dano.", 1) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& MatarProcesso::getIcone() const {
    static const std::vector<std::string> arte = {
        "..........",
        "..WWWWWW..",
        ".WWWWWWWW.",
        ".WKKWWKKW.",
        ".WKKWWKKW.",
        ".WWWKKWWW.",
        "..WWWWWW..",
        "..W.WW.W..",
        "..WWWWWW..",
        "..........",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): 200 de dano no chefe.
// Devolve a mensagem que aparece na tela.
std::string MatarProcesso::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-200);
    return TextFormat("Josivan matou o processo do chefe! %d de dano!", dano);
}

// =========================================================
// CARTA: Paz Interior  (Prof. Paulo, custa 2 cafes)
// Ideia: o professor acalma a turma: a cura principal do jogo.
// Efeito: cura 500 de vida do aluno.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfPaulo), que completa o resto (ATQ/DEF e cor).
PazInterior::PazInterior()
    : ProfPaulo("Paz Interior", "CURA",
                "Paulo respira fundo e a turma relaxa. O aluno recupera 500 LP.", 2) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& PazInterior::getIcone() const {
    static const std::vector<std::string> arte = {
        "..........",
        ".GGG..GGG.",
        "GGWGGGGGGG",
        "GWGGGGGGGG",
        "GGGGGGGGGG",
        ".GGGGGGGG.",
        "..GGGGGG..",
        "...GGGG...",
        "....GG....",
        "..........",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): cura 500 de vida do aluno.
// Devolve a mensagem que aparece na tela.
std::string PazInterior::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)inimigo;
    int cura = aluno.alterarLP(500);
    return TextFormat("Paulo ativou PAZ INTERIOR! O aluno recuperou %d LP.", cura);
}

// =========================================================
// CARTA: Calmaria do Banco  (Prof. Paulo, custa 1 cafe)
// Ideia: banco de dados em paz: defesa para o proximo ataque.
// Efeito: 300 de escudo para o aluno.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfPaulo), que completa o resto (ATQ/DEF e cor).
CalmariaDoBanco::CalmariaDoBanco()
    : ProfPaulo("Calmaria do Banco", "DEFESA",
                "Banco de dados em paz, nenhuma transacao perdida. "
                "Ganha 300 de ESCUDO contra o proximo ataque.", 1) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& CalmariaDoBanco::getIcone() const {
    static const std::vector<std::string> arte = {
        "..GGGGGG..",
        ".GWWWWWWG.",
        ".gGGGGGGg.",
        ".GggggggG.",
        ".gGGGGGGg.",
        ".GggggggG.",
        ".gGGGGGGg.",
        ".GggggggG.",
        "..gGGGGg..",
        "..........",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): 300 de escudo para o aluno.
// Devolve a mensagem que aparece na tela.
std::string CalmariaDoBanco::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)inimigo;
    aluno.ganharEscudo(300);
    return "Paulo trouxe a CALMARIA DO BANCO! +300 de escudo para o aluno.";
}

// =========================================================
// CARTA: Pausa pro Joguinho  (Prof. Paulo, custa de graca)
// Ideia: uma pausa que da energia: a carta de graca.
// Efeito: +1 cafe e compra 1 carta.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfPaulo), que completa o resto (ATQ/DEF e cor).
PausaProJoguinho::PausaProJoguinho()
    : ProfPaulo("Pausa pro Joguinho", "SUPORTE",
                "Paulo joga um joguinho e acalma a turma. Ganha +1 cafe e compra 1 carta.", 0) {}

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& PausaProJoguinho::getIcone() const {
    static const std::vector<std::string> arte = {
        "..........",
        "..........",
        ".GGGGGGGG.",
        "GGKGGGGRGG",
        "GKKKGGYGBG",
        "GGKGGGGWGG",
        "GGGGGGGGGG",
        "GGg....gGG",
        ".G......G.",
        "..........",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): +1 cafe e compra 1 carta.
// Devolve a mensagem que aparece na tela.
std::string PausaProJoguinho::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)inimigo;
    aluno.ganharCafe(1);
    aluno.pedirCompras(1);
    return "Pausa pro joguinho com o Paulo! +1 cafe e +1 carta.";
}

// =========================================================
// CARTA: Ponteiro Selvagem  (LENDARIA, Prof. Manzano, custa 2 cafes)
// Ideia: um ponteiro sem inicializar aponta para qualquer lugar: dano de sorte.
// Efeito: dano aleatorio entre 100 e 900.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfManzano), que completa o resto (ATQ/DEF e cor).
PonteiroSelvagem::PonteiroSelvagem()
    : ProfManzano("Ponteiro Selvagem", "ATAQUE",
                  "Um ponteiro sem inicializar aponta pra qualquer lugar: causa entre 100 e 900 de dano.", 2) {}

// Carta lendaria: sobrescreve ehLendaria() e devolve true (moldura dourada).
bool PonteiroSelvagem::ehLendaria() const { return true; }

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& PonteiroSelvagem::getIcone() const {
    static const std::vector<std::string> arte = {
        "..........",
        "......R...",
        "......RR..",
        "RRRRRRRRR.",
        "RRRRRRRRRR",
        "RRRRRRRRR.",
        "......RR..",
        "......R...",
        "..Y..Y..Y.",
        "..........",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): dano aleatorio entre 100 e 900.
// Devolve a mensagem que aparece na tela.
std::string PonteiroSelvagem::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-GetRandomValue(1, 9) * 100);
    return TextFormat("PONTEIRO SELVAGEM apontou pro chefe: %d de dano!", dano);
}

// =========================================================
// CARTA: Palestra de 3 Horas  (LENDARIA, Prof. Avelino, custa 3 cafes)
// Ideia: a palestra mais longa do mundo: o chefe dorme 2 turnos.
// Efeito: atordoa o chefe por 2 turnos.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfAvelino), que completa o resto (ATQ/DEF e cor).
PalestraDe3Horas::PalestraDe3Horas()
    : ProfAvelino("Palestra de 3 Horas", "CONTROLE",
                  "Avelino conta a historia da engenharia desde 1950. O chefe fica ATORDOADO por 2 turnos.", 3) {}

// Carta lendaria: sobrescreve ehLendaria() e devolve true (moldura dourada).
bool PalestraDe3Horas::ehLendaria() const { return true; }

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& PalestraDe3Horas::getIcone() const {
    static const std::vector<std::string> arte = {
        "...OOOO...",
        "..OWWWWO..",
        ".OWWWKWWO.",
        "OWWWWKWWWO",
        "OWWWWKWWWO",
        "OWWWWKKKWO",
        "OWWWWWWWWO",
        ".OWWWWWWO.",
        "..OWWWWO..",
        "...OOOO...",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): atordoa o chefe por 2 turnos.
// Devolve a mensagem que aparece na tela.
std::string PalestraDe3Horas::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    inimigo.atordoar(2);
    return "PALESTRA DE 3 HORAS! O chefe ficou ATORDOADO por 2 turnos!";
}

// =========================================================
// CARTA: Acesso Total  (LENDARIA, Prof. Josivan, custa 3 cafes)
// Ideia: Josivan vira administrador: a versao forte da Invasao do S.O.
// Efeito: 200 de dano e BIOS corrompida: 250 por turno durante 3 turnos.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfJosivan), que completa o resto (ATQ/DEF e cor).
AcessoTotal::AcessoTotal()
    : ProfJosivan("Acesso Total", "CONTINUO",
                  "Josivan vira administrador do sistema: 200 de dano e a BIOS "
                  "corrompe forte: 250 por turno por 3 turnos.", 3) {}

// Carta lendaria: sobrescreve ehLendaria() e devolve true (moldura dourada).
bool AcessoTotal::ehLendaria() const { return true; }

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& AcessoTotal::getIcone() const {
    static const std::vector<std::string> arte = {
        "..YYY.....",
        ".Y...Y....",
        ".Y...Y....",
        "..YYY.....",
        "...Y......",
        "...Y......",
        "...YYY....",
        "...Y......",
        "...YYY....",
        "..........",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): 200 de dano e BIOS corrompida: 250 por turno durante 3 turnos.
// Devolve a mensagem que aparece na tela.
std::string AcessoTotal::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-200);
    inimigo.aplicarCorrupcao(250, 3);
    return TextFormat("ACESSO TOTAL! %d de dano e a BIOS do chefe foi pro espaco!", dano);
}

// =========================================================
// CARTA: Encapsulamento  (LENDARIA, Prof. Paulo, custa 2 cafes)
// Ideia: dados privados ninguem toca: o pilar da POO virou carta de defesa.
// Efeito: 500 de escudo e cura 200 do aluno.
// =========================================================
// Construtor: passa nome, tipo, descricao e custo para a classe mae
// (ProfPaulo), que completa o resto (ATQ/DEF e cor).
Encapsulamento::Encapsulamento()
    : ProfPaulo("Encapsulamento", "DEFESA",
                "Dados privados ninguem toca! Ganha 500 de ESCUDO e cura 200 LP.", 2) {}

// Carta lendaria: sobrescreve ehLendaria() e devolve true (moldura dourada).
bool Encapsulamento::ehLendaria() const { return true; }

// Desenho da carta (10x10): cada letra e uma cor. static: criado uma vez so.
const std::vector<std::string>& Encapsulamento::getIcone() const {
    static const std::vector<std::string> arte = {
        "...gggg...",
        "..g....g..",
        "..g....g..",
        "GGGGGGGGGG",
        "GGGGYYGGGG",
        "GGGGYYGGGG",
        "GGGGGYGGGG",
        "GGGGGGGGGG",
        ".GGGGGGGG.",
        "..........",
    };
    return arte;
}

// Efeito (sobrescreve o virtual puro da Carta): 500 de escudo e cura 200 do aluno.
// Devolve a mensagem que aparece na tela.
std::string Encapsulamento::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)inimigo;
    aluno.ganharEscudo(500);
    int cura = aluno.alterarLP(200);
    return TextFormat("Paulo ativou ENCAPSULAMENTO! +500 de escudo e +%d LP.", cura);
}

// =========================================================
// CARTA: Aviso  (MALDICAO, custa 1 cafe)
// Ideia: carta inutil que os chefes colocam no seu baralho, como os avisos
// do compilador. So ocupa espaco na mao.
// Efeito: nenhum; ao ser jogada, sai do baralho de vez.
// =========================================================
// Construtor: herda direto de Carta (nao e de nenhum professor).
Aviso::Aviso()
    : Carta("Aviso", "COMPILADOR", "MALDICAO",
            "Nao faz nada, so ocupa espaco na mao. Ao ser jogada, sai do baralho de vez.",
            1, 0, 0, Color{190, 150, 20, 255}) {}

// Maldicao: sobrescreve ehMaldicao() e devolve true (sai do baralho ao ser jogada).
bool Aviso::ehMaldicao() const { return true; }

// Desenho do Aviso (triangulo amarelo de alerta).
const std::vector<std::string>& Aviso::getIcone() const {
    static const std::vector<std::string> arte = {
        "....YY....",
        "....YY....",
        "...YKKY...",
        "...YKKY...",
        "..YYKKYY..",
        "..YYKKYY..",
        ".YYYYYYYY.",
        ".YYYKKYYY.",
        "YYYYYYYYYY",
        "..........",
    };
    return arte;
}

// Efeito: nenhum. (void)aluno e (void)inimigo avisam o compilador que os
// parametros nao sao usados de proposito.
std::string Aviso::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    (void)inimigo;
    return "Voce ignorou o aviso (como todo programador). Ele sumiu do baralho.";
}

// Fabrica de cartas: recebe um numero (0 a 11 comuns, 12 a 15 lendarias) e
// devolve a carta como ponteiro para a classe base Carta.
std::unique_ptr<Carta> criarCarta(int id) {
    switch (id) {
        case 0:  return std::make_unique<FuriaDo1Porcento>();
        case 1:  return std::make_unique<ZeroCortado>();
        case 2:  return std::make_unique<CodigoPurista>();
        case 3:  return std::make_unique<LabiaInfinita>();
        case 4:  return std::make_unique<HistoriaLonga>();
        case 5:  return std::make_unique<CausoDeEngenharia>();
        case 6:  return std::make_unique<InvasaoDoSO>();
        case 7:  return std::make_unique<DDoSSilencioso>();
        case 8:  return std::make_unique<MatarProcesso>();
        case 9:  return std::make_unique<PazInterior>();
        case 10: return std::make_unique<CalmariaDoBanco>();
        case 11: return std::make_unique<PausaProJoguinho>();
        case 12: return std::make_unique<PonteiroSelvagem>();
        case 13: return std::make_unique<PalestraDe3Horas>();
        case 14: return std::make_unique<AcessoTotal>();
        default: return std::make_unique<Encapsulamento>();
    }
}

// Baralho inicial: 2 copias de cada uma das 12 cartas comuns (24 cartas).
// O vector guarda ponteiros para Carta, mas cada um aponta para uma carta diferente.
std::vector<std::unique_ptr<Carta>> criarBaralhoInicial() {
    std::vector<std::unique_ptr<Carta>> cartas;
    for (int copia = 0; copia < 2; copia++) {
        for (int id = 0; id < CARTAS_COMUNS; id++) cartas.push_back(criarCarta(id));
    }
    return cartas;
}
