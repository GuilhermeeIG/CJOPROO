#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Jogador.h"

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
    Reliquia(const std::string& nome, const std::string& descricao);
    virtual ~Reliquia() = default;
    const std::string& getNome() const;
    const std::string& getDescricao() const;

    virtual const std::vector<std::string>& getIcone() const = 0;  // 8x8

    virtual std::string aoIniciarLuta(Jogador& aluno);
    virtual std::string aoIniciarTurno(Jogador& aluno, int turno);
};

class PendriveDaSorte : public Reliquia {
public:
    PendriveDaSorte();
    const std::vector<std::string>& getIcone() const override;
    std::string aoIniciarTurno(Jogador& aluno, int turno) override;
};

class GarrafaDeCafe : public Reliquia {
public:
    GarrafaDeCafe();
    const std::vector<std::string>& getIcone() const override;
    std::string aoIniciarTurno(Jogador& aluno, int turno) override;
};

class FoneAntirruido : public Reliquia {
public:
    FoneAntirruido();
    const std::vector<std::string>& getIcone() const override;
    std::string aoIniciarLuta(Jogador& aluno) override;
};

class CadernoDoPaulo : public Reliquia {
public:
    CadernoDoPaulo();
    const std::vector<std::string>& getIcone() const override;
    std::string aoIniciarTurno(Jogador& aluno, int turno) override;
};

const int TOTAL_RELIQUIAS = 4;

std::unique_ptr<Reliquia> criarReliquia(int id);
