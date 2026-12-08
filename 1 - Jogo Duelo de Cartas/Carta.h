#pragma once

#include <raylib.h>

#include <string>
#include <vector>

#include "Jogador.h"
#include "Pixel.h"

// =========================================================
// ABSTRACAO + HERANCA
// "Carta" e um conceito generico: toda carta tem nome, custo,
// arte, status e UM efeito. Mas nao existe "uma carta qualquer"
// no jogo — por isso a classe e abstrata (tem metodos virtuais
// puros) e nao pode ser instanciada diretamente.
//
// Hierarquia:  Carta  ->  ProfManzano  ->  FuriaDo1Porcento
//              (base)     (professor)      (carta concreta)
// =========================================================
class Carta {
protected:
    // Protegidos: as subclasses enxergam, o resto do programa nao.
    std::string nome;        // Nome da carta. Ex.: "Furia do 1%"
    std::string professor;   // Ex.: "PROF. MANZANO"
    std::string tipo;        // ATAQUE, SUPORTE, CONTROLE...
    std::string descricao;   // Texto do efeito
    int custo;               // Cafes necessarios para jogar
    int ataque;              // Status do professor (estilo jogo de cartas)
    int defesa;
    Color corTema;
    Rectangle hitbox;        // Area clicavel/desenhavel na tela

public:
    static constexpr float LARGURA = 200;
    static constexpr float ALTURA = 300;

    Carta(const std::string& nome, const std::string& professor, const std::string& tipo,
          const std::string& descricao, int custo, int ataque, int defesa, Color cor);

    // Destrutor virtual: ao destruir via ponteiro para Carta (unique_ptr<Carta>),
    // o destrutor correto da subclasse tambem e chamado. Sem isso = comportamento indefinido.
    virtual ~Carta() = default;
    const std::string& getNome() const;
    int getCusto() const;
    Color getCorTema() const;
    Rectangle getHitbox() const;
    void setPosicao(float x, float y);

    // ===== POLIMORFISMO: cada carta concreta DEVE implementar =====
    // A arte da carta em pixel-art (10x10)
    virtual const std::vector<std::string>& getIcone() const = 0;
    // O efeito da carta. Retorna o texto do "Mensagem de Combate".
    virtual std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) = 0;

    // ===== Virtuais com versao padrao (subclasses PODEM sobrescrever) =====
    virtual bool ehLendaria() const;  // so aparece como recompensa
    virtual bool ehMaldicao() const;  // Aviso: sai do baralho ao ser jogada
    virtual std::string getClasseMae() const;  // usado no Raio-X

    // Desenho comum a todas as cartas, no estilo de um jogo de cartas.
    // "destacada" = mouse em cima; "jogavel" = tem cafe suficiente.
    virtual void desenhar(bool destacada, bool jogavel) const;

    // Verso da carta (usado nas pilhas de compra/descarte)
    static void desenharVerso(Rectangle r);
};
