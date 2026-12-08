// =========================================================
// Reliquias.cpp: as reliquias, itens que o aluno ganha ao vencer um chefe.
// Cada reliquia sobrescreve so o "gancho" que usa (aoIniciarLuta ou aoIniciarTurno).
// =========================================================
#include "Reliquias.h"

// Construtor: guarda o nome e a descricao da reliquia.
Reliquia::Reliquia(const std::string& nome, const std::string& descricao) : nome(nome), descricao(descricao) {}

// Nome da reliquia.
const std::string& Reliquia::getNome() const { return nome; }

// Descricao do efeito (aparece com o mouse em cima do icone).
const std::string& Reliquia::getDescricao() const { return descricao; }

// Versao padrao: nao faz nada no comeco da luta. As filhas PODEM sobrescrever.
// Devolve o texto que aparece na tela ("" = nada aconteceu).
std::string Reliquia::aoIniciarLuta(Jogador& aluno) {
    (void)aluno;
    return "";
}

// Versao padrao: nao faz nada no comeco do turno. As filhas PODEM sobrescrever.
std::string Reliquia::aoIniciarTurno(Jogador& aluno, int turno) {
    (void)aluno;
    (void)turno;
    return "";
}

// RELIQUIA: Pendrive da Sorte. Ideia: comecar cada luta com 1 carta a mais.
// Construtor: passa nome e descricao para a classe base Reliquia.
PendriveDaSorte::PendriveDaSorte() : Reliquia("Pendrive da Sorte", "+1 carta no primeiro turno de cada luta.") {}

// Desenho 8x8 da reliquia (aparece no canto da tela).
const std::vector<std::string>& PendriveDaSorte::getIcone() const {
    static const std::vector<std::string> arte = {
        "..LLLL..",
        "..LKKL..",
        "..LLLL..",
        ".BBBBBB.",
        ".BBYBBB.",
        ".BBBBBB.",
        ".BBBBBB.",
        "..BBBB..",
    };
    return arte;
}

// So no 1o turno da luta: pede 1 carta extra. (sobrescreve o aoIniciarTurno da classe base)
std::string PendriveDaSorte::aoIniciarTurno(Jogador& aluno, int turno) {
    if (turno != 1) return "";
    aluno.pedirCompras(1);
    return "Pendrive da Sorte: +1 carta";
}

// RELIQUIA: Garrafa de Cafe do Campus. Ideia: mais energia nas lutas longas.
// Construtor: passa nome e descricao para a classe base Reliquia.
GarrafaDeCafe::GarrafaDeCafe() : Reliquia("Garrafa de Cafe do Campus", "+1 cafe a cada 3 turnos.") {}

// Desenho 8x8 da reliquia (aparece no canto da tela).
const std::vector<std::string>& GarrafaDeCafe::getIcone() const {
    static const std::vector<std::string> arte = {
        "...LL...",
        "..CCCC..",
        ".CCCCCC.",
        ".CWWWWC.",
        ".CWCCWC.",
        ".CWWWWC.",
        ".CCCCCC.",
        "..CCCC..",
    };
    return arte;
}

// A cada 3 turnos (3, 6, 9...): +1 cafe. (sobrescreve o aoIniciarTurno da classe base)
std::string GarrafaDeCafe::aoIniciarTurno(Jogador& aluno, int turno) {
    if (turno % 3 != 0) return "";
    aluno.ganharCafe(1);
    return "Garrafa de Cafe: +1 cafe";
}

// RELIQUIA: Fone Antirruido. Ideia: comecar cada luta protegido.
// Construtor: passa nome e descricao para a classe base Reliquia.
FoneAntirruido::FoneAntirruido() : Reliquia("Fone Antirruido", "Comeca cada luta com 300 de escudo.") {}

// Desenho 8x8 da reliquia (aparece no canto da tela).
const std::vector<std::string>& FoneAntirruido::getIcone() const {
    static const std::vector<std::string> arte = {
        "..DDDD..",
        ".D....D.",
        "D......D",
        "D......D",
        "RR....RR",
        "RR....RR",
        "RR....RR",
        "........",
    };
    return arte;
}

// No comeco de cada luta: +300 de escudo. (sobrescreve o aoIniciarLuta da classe base)
std::string FoneAntirruido::aoIniciarLuta(Jogador& aluno) {
    aluno.ganharEscudo(300);
    return "Fone Antirruido: +300 escudo";
}

// RELIQUIA: Caderno do Paulo. Ideia: uma cura pequena e constante.
// Construtor: passa nome e descricao para a classe base Reliquia.
CadernoDoPaulo::CadernoDoPaulo() : Reliquia("Caderno do Paulo", "Cura 60 LP no inicio de cada turno.") {}

// Desenho 8x8 da reliquia (aparece no canto da tela).
const std::vector<std::string>& CadernoDoPaulo::getIcone() const {
    static const std::vector<std::string> arte = {
        ".GGGGGG.",
        "WGWWWWG.",
        ".GWKKWG.",
        "WGWWWWG.",
        ".GWKKWG.",
        "WGWWWWG.",
        ".GGGGGG.",
        "........",
    };
    return arte;
}

// Todo turno cura 60 LP (com a vida cheia, nao mostra nada). (sobrescreve o aoIniciarTurno da classe base)
std::string CadernoDoPaulo::aoIniciarTurno(Jogador& aluno, int turno) {
    (void)turno;
    int cura = aluno.alterarLP(60);
    return cura > 0 ? "Caderno do Paulo: +" + std::to_string(cura) + " LP" : "";
}

// Fabrica de reliquias: devolve a reliquia pelo numero (0 a 3).
std::unique_ptr<Reliquia> criarReliquia(int id) {
    switch (id) {
        case 0:  return std::make_unique<PendriveDaSorte>();
        case 1:  return std::make_unique<GarrafaDeCafe>();
        case 2:  return std::make_unique<FoneAntirruido>();
        default: return std::make_unique<CadernoDoPaulo>();
    }
}
