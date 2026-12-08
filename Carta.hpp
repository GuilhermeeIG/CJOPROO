#pragma once

#include <raylib.h>

#include <string>

#include "Jogador.hpp"

// =========================================================
// Carta.hpp  -  ABSTRACAO
//
// "Carta" e uma ideia generica: toda carta tem nome, professor,
// descricao, custo e UM efeito. Mas nao existe "uma carta
// qualquer" no jogo, por isso a classe e ABSTRATA: tem um
// metodo virtual puro (= 0) e nao pode ser criada sozinha.
//
// Cada carta de verdade (Professores.hpp) e obrigada a
// escrever o seu proprio aplicarEfeito.
// =========================================================
class Carta {
protected:
    // protected: as classes filhas enxergam, o resto do programa nao
    std::string nome;        // "\n" quebra a linha na hora de desenhar
    std::string professor;
    std::string descricao;
    int custo;               // quantos cafes custa para jogar
    Color cor;               // cor do professor

public:
    Carta(const std::string& nome, const std::string& professor,
          const std::string& descricao, int custo, Color cor)
        : nome(nome), professor(professor), descricao(descricao), custo(custo), cor(cor) {}

    // Destrutor virtual: ao apagar a carta pelo ponteiro da base
    // (unique_ptr<Carta>), o destrutor da classe filha tambem roda.
    virtual ~Carta() = default;

    int getCusto() const { return custo; }

    // ===== METODO VIRTUAL PURO =====
    // Cada carta faz uma coisa diferente. Devolve o texto que
    // aparece na tela contando o que aconteceu.
    virtual std::string aplicarEfeito(Jogador& aluno, Jogador& chefe) = 0;

    // Desenho igual para todas as cartas
    void desenhar(Rectangle area, bool podeJogar) const {
        int x = (int)area.x;
        int y = (int)area.y;
        int largura = (int)area.width;
        int altura = (int)area.height;

        DrawRectangleRec(area, Color{38, 32, 58, 255});               // fundo
        DrawRectangleLinesEx(area, 4, cor);                           // moldura
        DrawRectangle(x + 8, y + 8, largura - 16, 56, cor);           // faixa do nome
        DrawText(nome.c_str(), x + 16, y + 14, 20, WHITE);            // nome
        DrawText(professor.c_str(), x + 16, y + 76, 10, LIGHTGRAY);   // professor
        DrawText(descricao.c_str(), x + 16, y + 100, 20, WHITE);      // efeito

        // Custo no rodape
        DrawRectangle(x + 8, y + altura - 44, largura - 16, 36, Color{12, 10, 20, 255});
        DrawText(TextFormat("CUSTO: %d CAFE%s", custo, custo > 1 ? "S" : ""), x + 16, y + altura - 36, 20, GOLD);

        // Sem cafe suficiente: a carta fica escura
        if (!podeJogar) DrawRectangleRec(area, Fade(BLACK, 0.5f));
    }
};
