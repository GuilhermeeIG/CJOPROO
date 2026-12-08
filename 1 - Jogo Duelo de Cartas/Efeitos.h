#pragma once

#include <raylib.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "Pixel.h"

// =========================================================
// EFEITOS VISUAIS ("sensacao de jogo"), todos 2D e em pixel:
// particulas, numeros flutuantes, carta voando ate o alvo,
// tremor de tela e clarao vermelho.
// =========================================================

struct Particula {
    Vector2 pos;
    Vector2 vel;
    Color cor;
    float vida;
    float vidaMaxima;
    int tamanho;
    float gravidade;
};

struct TextoFlutuante {
    std::string texto;
    Vector2 pos;
    Color cor;
    float vida;
};

struct CartaVoando {
    std::vector<std::string> icone;  // copia da arte (a carta original ja foi pro descarte)
    Color cor;
    Rectangle origem;
    Vector2 destino;
    float progresso;  // 0 -> 1
};

class Efeitos {
private:
    std::vector<Particula> particulas;
    std::vector<TextoFlutuante> textos;
    std::vector<CartaVoando> cartas;
    float tremor = 0;  // intensidade em pixels
    float clarao = 0;   // opacidade do clarao vermelho

    static float aleatorio(float min, float max);

public:
    void explosao(Vector2 centro, Color cor, int quantidade, float forca = 280);
    void brilhoSubindo(Rectangle area, Color cor, int quantidade);
    void confete(int quantidade);
    void texto(const std::string& t, Vector2 pos, Color cor);
    void cartaVoando(const std::vector<std::string>& icone, Color cor, Rectangle origem, Vector2 destino);
    void tremer(float intensidade);
    void piscarVermelho(float intensidade);
    void limpar();
    void atualizar(float dt);

    // Deslocamento aleatorio da "camera" enquanto a tela treme
    Vector2 deslocamentoTremor() const;
    void desenhar() const;
    void desenharClarao() const;
};
