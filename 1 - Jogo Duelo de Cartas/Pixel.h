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

// Converte um caractere da figura em cor ('.' = transparente)
Color corDoPixel(char c);

// Desenha uma figura: cada caractere vira um bloco "escala x escala".
// Se "tinta" for uma cor visivel, todos os pixels saem nessa cor
// (ex.: branco quando o chefe leva dano).
void desenharFigura(const std::vector<std::string>& figura, int x, int y, int escala,
                    Color tinta = BLANK);

// Painel com cantos "em degrau", tipico de jogos 8/16-bit
void desenharPainel(Rectangle r, Color fundo, Color borda, int px = 4);

// Barra de vida em blocos (segmentada)
void desenharBarraVida(int x, int y, int largura, int lp, int lpMax, Color cor);

// A fonte padrao da Raylib e pixelada em 10px: so usamos 10, 20 e 40
// para ficar nitido. Se nao couber em 20, cai para 10.
int fonteQueCabe(const std::string& texto, int fonte, int larguraMax);

// Texto com quebra de linha automatica. Retorna quantas linhas usou.
int desenharTextoQuebrado(const std::string& texto, int x, int y, int larguraMax,
                          int tamanhoFonte, Color cor, int espacoLinha);

// Xicara de cafe 8x8 (icone da energia)
const std::vector<std::string>& figuraCafe();

}  // namespace Pixel
