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
    // Construtor: guarda o nome e a descricao da reliquia.
    Reliquia(const std::string& nome, const std::string& descricao);
    virtual ~Reliquia() = default;

    // Nome da reliquia.
    const std::string& getNome() const;

    // Descricao do efeito (aparece com o mouse em cima do icone).
    const std::string& getDescricao() const;

    // Desenho 8x8 da reliquia. Virtual puro: cada reliquia tem o seu.
    virtual const std::vector<std::string>& getIcone() const = 0;  // 8x8

    // Versao padrao: nao faz nada no comeco da luta. As filhas PODEM sobrescrever.
    // Devolve o texto que aparece na tela ("" = nada aconteceu).
    virtual std::string aoIniciarLuta(Jogador& aluno);

    // Versao padrao: nao faz nada no comeco do turno. As filhas PODEM sobrescrever.
    virtual std::string aoIniciarTurno(Jogador& aluno, int turno);
};

// Pendrive da Sorte: So no 1o turno da luta: pede 1 carta extra.
class PendriveDaSorte : public Reliquia {
public:
    // RELIQUIA: Pendrive da Sorte. Ideia: comecar cada luta com 1 carta a mais.
    // Construtor: passa nome e descricao para a classe base Reliquia.
    PendriveDaSorte();

    // Desenho 8x8 da reliquia (aparece no canto da tela).
    const std::vector<std::string>& getIcone() const override;

    // So no 1o turno da luta: pede 1 carta extra. (sobrescreve o aoIniciarTurno da classe base)
    std::string aoIniciarTurno(Jogador& aluno, int turno) override;
};

// Garrafa de Cafe do Campus: A cada 3 turnos (3, 6, 9...): +1 cafe.
class GarrafaDeCafe : public Reliquia {
public:
    // RELIQUIA: Garrafa de Cafe do Campus. Ideia: mais energia nas lutas longas.
    // Construtor: passa nome e descricao para a classe base Reliquia.
    GarrafaDeCafe();

    // Desenho 8x8 da reliquia (aparece no canto da tela).
    const std::vector<std::string>& getIcone() const override;

    // A cada 3 turnos (3, 6, 9...): +1 cafe. (sobrescreve o aoIniciarTurno da classe base)
    std::string aoIniciarTurno(Jogador& aluno, int turno) override;
};

// Fone Antirruido: No comeco de cada luta: +300 de escudo.
class FoneAntirruido : public Reliquia {
public:
    // RELIQUIA: Fone Antirruido. Ideia: comecar cada luta protegido.
    // Construtor: passa nome e descricao para a classe base Reliquia.
    FoneAntirruido();

    // Desenho 8x8 da reliquia (aparece no canto da tela).
    const std::vector<std::string>& getIcone() const override;

    // No comeco de cada luta: +300 de escudo. (sobrescreve o aoIniciarLuta da classe base)
    std::string aoIniciarLuta(Jogador& aluno) override;
};

// Caderno do Paulo: Todo turno cura 60 LP (com a vida cheia, nao mostra nada).
class CadernoDoPaulo : public Reliquia {
public:
    // RELIQUIA: Caderno do Paulo. Ideia: uma cura pequena e constante.
    // Construtor: passa nome e descricao para a classe base Reliquia.
    CadernoDoPaulo();

    // Desenho 8x8 da reliquia (aparece no canto da tela).
    const std::vector<std::string>& getIcone() const override;

    // Todo turno cura 60 LP (com a vida cheia, nao mostra nada). (sobrescreve o aoIniciarTurno da classe base)
    std::string aoIniciarTurno(Jogador& aluno, int turno) override;
};

const int TOTAL_RELIQUIAS = 4;

// Fabrica de reliquias: devolve a reliquia pelo numero (0 a 3).
std::unique_ptr<Reliquia> criarReliquia(int id);
