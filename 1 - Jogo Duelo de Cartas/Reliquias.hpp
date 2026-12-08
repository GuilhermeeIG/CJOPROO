#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Jogador.hpp"

// =========================================================
// RELIQUIAS: itens passivos ganhos ao vencer um chefe.
// A classe base tem "ganchos" virtuais com versao padrao que
// nao faz nada; cada reliquia sobrescreve so o gancho que usa.
// Retornam um texto curto quando fazem efeito ("" = nada).
// =========================================================
class Reliquia {
protected:
    std::string nome;
    std::string descricao;

public:
    Reliquia(const std::string& nome, const std::string& descricao) : nome(nome), descricao(descricao) {}
    virtual ~Reliquia() = default;

    const std::string& getNome() const { return nome; }
    const std::string& getDescricao() const { return descricao; }

    virtual const std::vector<std::string>& getIcone() const = 0;  // 8x8

    virtual std::string aoIniciarLuta(Jogador& aluno) {
        (void)aluno;
        return "";
    }
    virtual std::string aoIniciarTurno(Jogador& aluno, int turno) {
        (void)aluno;
        (void)turno;
        return "";
    }
};

class PendriveDaSorte : public Reliquia {
public:
    PendriveDaSorte() : Reliquia("Pendrive da Sorte", "+1 carta no primeiro turno de cada luta.") {}

    const std::vector<std::string>& getIcone() const override {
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

    std::string aoIniciarTurno(Jogador& aluno, int turno) override {
        if (turno != 1) return "";
        aluno.pedirCompras(1);
        return "Pendrive da Sorte: +1 carta";
    }
};

class GarrafaDeCafe : public Reliquia {
public:
    GarrafaDeCafe() : Reliquia("Garrafa de Cafe do Campus", "+1 cafe a cada 3 turnos.") {}

    const std::vector<std::string>& getIcone() const override {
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

    std::string aoIniciarTurno(Jogador& aluno, int turno) override {
        if (turno % 3 != 0) return "";
        aluno.ganharCafe(1);
        return "Garrafa de Cafe: +1 cafe";
    }
};

class FoneAntirruido : public Reliquia {
public:
    FoneAntirruido() : Reliquia("Fone Antirruido", "Comeca cada luta com 300 de escudo.") {}

    const std::vector<std::string>& getIcone() const override {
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

    std::string aoIniciarLuta(Jogador& aluno) override {
        aluno.ganharEscudo(300);
        return "Fone Antirruido: +300 escudo";
    }
};

class CadernoDoPaulo : public Reliquia {
public:
    CadernoDoPaulo() : Reliquia("Caderno do Paulo", "Cura 60 LP no inicio de cada turno.") {}

    const std::vector<std::string>& getIcone() const override {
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

    std::string aoIniciarTurno(Jogador& aluno, int turno) override {
        (void)turno;
        int cura = aluno.alterarLP(60);
        return cura > 0 ? "Caderno do Paulo: +" + std::to_string(cura) + " LP" : "";
    }
};

const int TOTAL_RELIQUIAS = 4;

inline std::unique_ptr<Reliquia> criarReliquia(int id) {
    switch (id) {
        case 0:  return std::make_unique<PendriveDaSorte>();
        case 1:  return std::make_unique<GarrafaDeCafe>();
        case 2:  return std::make_unique<FoneAntirruido>();
        default: return std::make_unique<CadernoDoPaulo>();
    }
}
