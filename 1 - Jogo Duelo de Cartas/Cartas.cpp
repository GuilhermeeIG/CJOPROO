#include "Cartas.h"

FuriaDo1Porcento::FuriaDo1Porcento()
    : ProfManzano("Furia do 1%", "ATAQUE",
                  "So os 1% programadores cortam o zero. Causa 400 de dano no chefe.", 2) {}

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

std::string FuriaDo1Porcento::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-400);
    return TextFormat("Manzano usou FURIA DO 1%%! %d de dano no chefe!", dano);
}

ZeroCortado::ZeroCortado()
    : ProfManzano("Zero Cortado", "ATAQUE",
                  "Causa 150 de dano. Se o chefe estiver ATORDOADO, causa o dobro (300).", 1) {}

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

std::string ZeroCortado::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    bool combo = inimigo.estaAtordoado();
    int dano = -inimigo.alterarLP(combo ? -300 : -150);
    if (combo) return TextFormat("COMBO! Zero Cortado no chefe atordoado: %d de dano!", dano);
    return TextFormat("Manzano cortou o zero! %d de dano no chefe.", dano);
}

CodigoPurista::CodigoPurista()
    : ProfManzano("Codigo Purista", "ATAQUE+",
                  "C++ puro, sem biblioteca nenhuma! 700 de dano no chefe, "
                  "mas o aluno perde 150 LP de estresse.", 3) {}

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

std::string CodigoPurista::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    int dano = -inimigo.alterarLP(-700);
    int estresse = -aluno.alterarLP(-150);
    return TextFormat("CODIGO PURISTA! %d de dano no chefe... e -%d LP de estresse no aluno.", dano, estresse);
}

LabiaInfinita::LabiaInfinita()
    : ProfAvelino("Labia Infinita", "CONTROLE",
                  "Uma historia que nunca acaba. O chefe fica ATORDOADO e perde o proximo ataque.", 2) {}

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

std::string LabiaInfinita::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    inimigo.atordoar(1);
    return "Avelino ativou LABIA INFINITA! O chefe ficou ATORDOADO!";
}

HistoriaLonga::HistoriaLonga()
    : ProfAvelino("Historia Longa", "CONTROLE",
                  "Causa 150 de dano e o chefe fica com PREGUICA: proximo ataque dele cai 150.", 1) {}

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

std::string HistoriaLonga::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-150);
    inimigo.aplicarPreguica(150);
    return TextFormat("Avelino contou uma historia longa... %d de dano e o chefe ficou com PREGUICA!", dano);
}

CausoDeEngenharia::CausoDeEngenharia()
    : ProfAvelino("Causo de Engenharia", "SUPORTE",
                  "Todo causo do Avelino ensina alguma coisa. Compre 2 cartas.", 1) {}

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

std::string CausoDeEngenharia::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)inimigo;
    aluno.pedirCompras(2);
    return "Avelino contou um causo de engenharia! Voce comprou 2 cartas.";
}

InvasaoDoSO::InvasaoDoSO()
    : ProfJosivan("Invasao do S.O.", "CONTINUO",
                  "Josivan invade o sistema e danifica a BIOS: 100 de dano agora "
                  "e 150 por turno durante 3 turnos.", 2) {}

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

std::string InvasaoDoSO::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-100);
    inimigo.aplicarCorrupcao(150, 3);
    return TextFormat("Josivan invadiu o S.O.! %d de dano e a BIOS do chefe foi CORROMPIDA!", dano);
}

DDoSSilencioso::DDoSSilencioso()
    : ProfJosivan("DDoS Silencioso", "ATAQUE",
                  "Rouba dados pela rede: 300 de dano no chefe e cura 100 LP do aluno.", 2) {}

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

std::string DDoSSilencioso::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    int dano = -inimigo.alterarLP(-300);
    int cura = aluno.alterarLP(100);
    return TextFormat("Josivan lancou um DDoS! %d de dano no chefe e +%d LP pro aluno!", dano, cura);
}

MatarProcesso::MatarProcesso()
    : ProfJosivan("Matar Processo", "ATAQUE",
                  "Mata o processo do chefe sem do nem piedade. 200 de dano.", 1) {}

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

std::string MatarProcesso::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-200);
    return TextFormat("Josivan matou o processo do chefe! %d de dano!", dano);
}

PazInterior::PazInterior()
    : ProfPaulo("Paz Interior", "CURA",
                "Paulo respira fundo e a turma relaxa. O aluno recupera 500 LP.", 2) {}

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

std::string PazInterior::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)inimigo;
    int cura = aluno.alterarLP(500);
    return TextFormat("Paulo ativou PAZ INTERIOR! O aluno recuperou %d LP.", cura);
}

CalmariaDoBanco::CalmariaDoBanco()
    : ProfPaulo("Calmaria do Banco", "DEFESA",
                "Banco de dados em paz, nenhuma transacao perdida. "
                "Ganha 300 de ESCUDO contra o proximo ataque.", 1) {}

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

std::string CalmariaDoBanco::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)inimigo;
    aluno.ganharEscudo(300);
    return "Paulo trouxe a CALMARIA DO BANCO! +300 de escudo para o aluno.";
}

PausaProJoguinho::PausaProJoguinho()
    : ProfPaulo("Pausa pro Joguinho", "SUPORTE",
                "Paulo joga um joguinho e acalma a turma. Ganha +1 cafe e compra 1 carta.", 0) {}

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

std::string PausaProJoguinho::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)inimigo;
    aluno.ganharCafe(1);
    aluno.pedirCompras(1);
    return "Pausa pro joguinho com o Paulo! +1 cafe e +1 carta.";
}

PonteiroSelvagem::PonteiroSelvagem()
    : ProfManzano("Ponteiro Selvagem", "ATAQUE",
                  "Um ponteiro sem inicializar aponta pra qualquer lugar: causa entre 100 e 900 de dano.", 2) {}

bool PonteiroSelvagem::ehLendaria() const { return true; }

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

std::string PonteiroSelvagem::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-GetRandomValue(1, 9) * 100);
    return TextFormat("PONTEIRO SELVAGEM apontou pro chefe: %d de dano!", dano);
}

PalestraDe3Horas::PalestraDe3Horas()
    : ProfAvelino("Palestra de 3 Horas", "CONTROLE",
                  "Avelino conta a historia da engenharia desde 1950. O chefe fica ATORDOADO por 2 turnos.", 3) {}

bool PalestraDe3Horas::ehLendaria() const { return true; }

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

std::string PalestraDe3Horas::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    inimigo.atordoar(2);
    return "PALESTRA DE 3 HORAS! O chefe ficou ATORDOADO por 2 turnos!";
}

AcessoTotal::AcessoTotal()
    : ProfJosivan("Acesso Total", "CONTINUO",
                  "Josivan vira administrador do sistema: 200 de dano e a BIOS "
                  "corrompe forte: 250 por turno por 3 turnos.", 3) {}

bool AcessoTotal::ehLendaria() const { return true; }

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

std::string AcessoTotal::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    int dano = -inimigo.alterarLP(-200);
    inimigo.aplicarCorrupcao(250, 3);
    return TextFormat("ACESSO TOTAL! %d de dano e a BIOS do chefe foi pro espaco!", dano);
}

Encapsulamento::Encapsulamento()
    : ProfPaulo("Encapsulamento", "DEFESA",
                "Dados privados ninguem toca! Ganha 500 de ESCUDO e cura 200 LP.", 2) {}

bool Encapsulamento::ehLendaria() const { return true; }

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

std::string Encapsulamento::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)inimigo;
    aluno.ganharEscudo(500);
    int cura = aluno.alterarLP(200);
    return TextFormat("Paulo ativou ENCAPSULAMENTO! +500 de escudo e +%d LP.", cura);
}

Aviso::Aviso()
    : Carta("Aviso", "COMPILADOR", "MALDICAO",
            "Nao faz nada, so ocupa espaco na mao. Ao ser jogada, sai do baralho de vez.",
            1, 0, 0, Color{190, 150, 20, 255}) {}

bool Aviso::ehMaldicao() const { return true; }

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

std::string Aviso::aplicarEfeito(Jogador& aluno, Jogador& inimigo) {
    (void)aluno;
    (void)inimigo;
    return "Voce ignorou o aviso (como todo programador). Ele sumiu do baralho.";
}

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

// Baralho inicial: 2 copias de cada carta comum (24 cartas).
// O vector guarda ponteiros para a CLASSE BASE (Carta), mas cada
// elemento e, na verdade, uma carta concreta diferente.
std::vector<std::unique_ptr<Carta>> criarBaralhoInicial() {
    std::vector<std::unique_ptr<Carta>> cartas;
    for (int copia = 0; copia < 2; copia++) {
        for (int id = 0; id < CARTAS_COMUNS; id++) cartas.push_back(criarCarta(id));
    }
    return cartas;
}
