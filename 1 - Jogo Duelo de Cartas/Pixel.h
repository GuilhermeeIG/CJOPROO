#pragma once

#include <raylib.h>

#include <sstream>
#include <string>
#include <vector>

// =========================================================
// Utilitarios de desenho no estilo PIXEL-ART (100% 2D).
// Nada de imagens externas: as "figuras" sao vetores de
// strings, onde cada caractere vira um quadradinho colorido.
// =========================================================
namespace Pixel {

// Paleta retro
const Color FUNDO   = {20, 16, 32, 255};
const Color PAINEL  = {38, 32, 58, 255};
const Color ESCURO  = {12, 10, 20, 255};
const Color BORDA   = {236, 232, 214, 255};
const Color AMARELO = {255, 214, 64, 255};
const Color CINZA   = {150, 146, 170, 255};
const Color CAFE    = {150, 90, 50, 255};
const Color ROXO    = {170, 90, 240, 255};
const Color AZUL    = {70, 140, 255, 255};

// Converte uma letra da figura em cor (R vermelho, K preto, '.' transparente...).
Color corDoPixel(char c);

// Desenha uma figura feita de texto: cada letra vira um quadradinho colorido
// de "escala x escala" pixels. Se "tinta" for visivel, pinta tudo dessa cor
// (e assim que o chefe fica branco quando leva dano).
void desenharFigura(const std::vector<std::string>& figura, int x, int y, int escala,
                    Color tinta = BLANK);

// Desenha um painel com os cantos "em degrau", como nos jogos antigos.
void desenharPainel(Rectangle r, Color fundo, Color borda, int px = 4);

// Barra de vida feita de 25 blocos; os blocos cheios mostram a vida que resta.
void desenharBarraVida(int x, int y, int largura, int lp, int lpMax, Color cor);

// Escolhe o tamanho da fonte: se o texto nao cabe na largura, cai pela metade (20 -> 10).
int fonteQueCabe(const std::string& texto, int fonte, int larguraMax);

// Escreve um texto quebrando a linha quando passa da largura.
// Devolve quantas linhas usou.
int desenharTextoQuebrado(const std::string& texto, int x, int y, int larguraMax,
                          int tamanhoFonte, Color cor, int espacoLinha);

// Desenho da xicara de cafe (icone da energia).
const std::vector<std::string>& figuraCafe();

}  // namespace Pixel
