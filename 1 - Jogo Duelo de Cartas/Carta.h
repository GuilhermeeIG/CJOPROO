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

    // Construtor: guarda os dados da carta. A posicao (hitbox) comeca em 0,0
    // e depois o Jogo muda com setPosicao().
    Carta(const std::string& nome, const std::string& professor, const std::string& tipo,
          const std::string& descricao, int custo, int ataque, int defesa, Color cor);

    // Destrutor virtual: ao destruir via ponteiro para Carta (unique_ptr<Carta>),
    // o destrutor correto da subclasse tambem e chamado. Sem isso = comportamento indefinido.
    virtual ~Carta() = default;

    // Nome da carta (ex.: "Furia do 1%").
    const std::string& getNome() const;

    // Quantos cafes custa para jogar.
    int getCusto() const;

    // Cor do professor da carta (vermelho, laranja, azul ou verde).
    Color getCorTema() const;

    // Retangulo da carta na tela (usado para desenhar e para saber se foi clicada).
    Rectangle getHitbox() const;

    // Muda a posicao da carta na tela.
    void setPosicao(float x, float y);

    // ===== POLIMORFISMO: cada carta concreta DEVE implementar =====
    // Desenho da carta em pixel-art. Virtual puro (= 0): cada carta e OBRIGADA a ter o seu.
    virtual const std::vector<std::string>& getIcone() const = 0;

    // Efeito da carta. Virtual puro (= 0): cada carta faz uma coisa diferente.
    virtual std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) = 0;

    // ===== Virtuais com versao padrao (subclasses PODEM sobrescrever) =====
    // Versao padrao: a carta NAO e lendaria. As 4 lendarias sobrescrevem e devolvem true.
    virtual bool ehLendaria() const;  // so aparece como recompensa

    // Versao padrao: a carta NAO e maldicao. So o Aviso sobrescreve e devolve true.
    virtual bool ehMaldicao() const;  // Aviso: sai do baralho ao ser jogada

    // Texto com a classe mae, mostrado no Raio-X (F1). Cada professor sobrescreve.
    virtual std::string getClasseMae() const;  // usado no Raio-X

    // Desenha a carta inteira: moldura, nome, arte, custo, professor, descricao e ATQ/DEF.
    // "destacada" = mouse em cima; "jogavel" = o aluno tem cafe para jogar.
    // E igual para todas as cartas, por isso fica na classe base.
    virtual void desenhar(bool destacada, bool jogavel) const;

    // Desenha as costas da carta (pilhas de compra e descarte).
    // static: nao precisa de uma carta para ser chamada.
    static void desenharVerso(Rectangle r);
};
