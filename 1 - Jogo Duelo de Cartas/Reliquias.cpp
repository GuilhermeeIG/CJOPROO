#include "Reliquias.h"

Reliquia::Reliquia(const std::string& nome, const std::string& descricao) : nome(nome), descricao(descricao) {}

const std::string& Reliquia::getNome() const { return nome; }

const std::string& Reliquia::getDescricao() const { return descricao; }

std::string Reliquia::aoIniciarLuta(Jogador& aluno) {
    (void)aluno;
    return "";
}

std::string Reliquia::aoIniciarTurno(Jogador& aluno, int turno) {
    (void)aluno;
    (void)turno;
    return "";
}

PendriveDaSorte::PendriveDaSorte() : Reliquia("Pendrive da Sorte", "+1 carta no primeiro turno de cada luta.") {}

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

std::string PendriveDaSorte::aoIniciarTurno(Jogador& aluno, int turno) {
    if (turno != 1) return "";
    aluno.pedirCompras(1);
    return "Pendrive da Sorte: +1 carta";
}

GarrafaDeCafe::GarrafaDeCafe() : Reliquia("Garrafa de Cafe do Campus", "+1 cafe a cada 3 turnos.") {}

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

std::string GarrafaDeCafe::aoIniciarTurno(Jogador& aluno, int turno) {
    if (turno % 3 != 0) return "";
    aluno.ganharCafe(1);
    return "Garrafa de Cafe: +1 cafe";
}

FoneAntirruido::FoneAntirruido() : Reliquia("Fone Antirruido", "Comeca cada luta com 300 de escudo.") {}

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

std::string FoneAntirruido::aoIniciarLuta(Jogador& aluno) {
    aluno.ganharEscudo(300);
    return "Fone Antirruido: +300 escudo";
}

CadernoDoPaulo::CadernoDoPaulo() : Reliquia("Caderno do Paulo", "Cura 60 LP no inicio de cada turno.") {}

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

std::string CadernoDoPaulo::aoIniciarTurno(Jogador& aluno, int turno) {
    (void)turno;
    int cura = aluno.alterarLP(60);
    return cura > 0 ? "Caderno do Paulo: +" + std::to_string(cura) + " LP" : "";
}

std::unique_ptr<Reliquia> criarReliquia(int id) {
    switch (id) {
        case 0:  return std::make_unique<PendriveDaSorte>();
        case 1:  return std::make_unique<GarrafaDeCafe>();
        case 2:  return std::make_unique<FoneAntirruido>();
        default: return std::make_unique<CadernoDoPaulo>();
    }
}
