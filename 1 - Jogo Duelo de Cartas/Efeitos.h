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

    // Numero aleatorio com casas decimais entre min e max (a Raylib so sorteia inteiros).
    static float aleatorio(float min, float max);

public:
    // Explosao: cria varias particulas no centro, cada uma com direcao e velocidade
    // aleatorias. Depois a gravidade puxa elas para baixo.
    void explosao(Vector2 centro, Color cor, int quantidade, float forca = 280);

    // Brilho subindo (cura e escudo): particulas sem gravidade que sobem devagar.
    void brilhoSubindo(Rectangle area, Color cor, int quantidade);

    // Confete da vitoria: particulas coloridas caindo do topo da tela.
    void confete(int quantidade);

    // Texto flutuante (ex.: "-400") que sobe e some em 1,3 segundo.
    void texto(const std::string& t, Vector2 pos, Color cor);

    // Animacao da carta jogada voando ate o alvo (chefe ou aluno).
    void cartaVoando(const std::vector<std::string>& icone, Color cor, Rectangle origem, Vector2 destino);

    // Faz a tela tremer (numero maior = tremor mais forte).
    void tremer(float intensidade);

    // Pisca a tela de vermelho (quando o aluno leva dano).
    void piscarVermelho(float intensidade);

    // Apaga todos os efeitos (ao voltar para o menu ou comecar outra partida).
    void limpar();

    // Roda 1 vez por quadro: move tudo e diminui o tempo de vida de cada efeito.
    // dt = tempo desde o ultimo quadro; assim a animacao tem a mesma
    // velocidade em qualquer computador.
    void atualizar(float dt);

    // Quanto a camera deve se mexer agora para a tela tremer (valor aleatorio).
    Vector2 deslocamentoTremor() const;

    // Desenha as cartas voando, as particulas e os textos flutuantes.
    void desenhar() const;

    // Desenha o clarao vermelho por cima da tela inteira (vai ficando transparente).
    void desenharClarao() const;
};
