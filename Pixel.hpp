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
inline Color corDoPixel(char c) {
    switch (c) {
        case 'K': return BLACK;
        case 'W': return WHITE;
        case 'R': return {220, 40, 52, 255};
        case 'r': return {120, 16, 32, 255};
        case 'Y': return AMARELO;
        case 'O': return {255, 150, 30, 255};
        case 'B': return AZUL;
        case 'b': return {30, 60, 160, 255};
        case 'G': return {60, 200, 80, 255};
        case 'g': return {20, 110, 50, 255};
        case 'L': return LIGHTGRAY;
        case 'D': return {80, 78, 96, 255};
        case 'C': return CAFE;
        case 'P': return ROXO;
        default:  return BLANK;
    }
}

// Desenha uma figura: cada caractere vira um bloco "escala x escala".
// Se "tinta" for uma cor visivel, todos os pixels saem nessa cor
// (ex.: branco quando o chefe leva dano).
inline void desenharFigura(const std::vector<std::string>& figura, int x, int y, int escala,
                           Color tinta = BLANK) {
    for (size_t linha = 0; linha < figura.size(); linha++) {
        for (size_t col = 0; col < figura[linha].size(); col++) {
            Color cor = corDoPixel(figura[linha][col]);
            if (cor.a == 0) continue;
            if (tinta.a > 0) cor = tinta;
            DrawRectangle(x + (int)col * escala, y + (int)linha * escala, escala, escala, cor);
        }
    }
}

// Painel com cantos "em degrau", tipico de jogos 8/16-bit
inline void desenharPainel(Rectangle r, Color fundo, Color borda, int px = 4) {
    int x = (int)r.x, y = (int)r.y, w = (int)r.width, h = (int)r.height;
    DrawRectangle(x + px, y, w - 2 * px, h, borda);
    DrawRectangle(x, y + px, w, h - 2 * px, borda);
    DrawRectangle(x + 2 * px, y + px, w - 4 * px, h - 2 * px, fundo);
    DrawRectangle(x + px, y + 2 * px, w - 2 * px, h - 4 * px, fundo);
}

// Barra de vida em blocos (segmentada)
inline void desenharBarraVida(int x, int y, int largura, int lp, int lpMax, Color cor) {
    const int segmentos = 25, gap = 2, altura = 14;
    int larguraSeg = (largura - (segmentos - 1) * gap) / segmentos;
    int cheios = (lp * segmentos + lpMax - 1) / lpMax;  // arredonda pra cima
    for (int i = 0; i < segmentos; i++) {
        DrawRectangle(x + i * (larguraSeg + gap), y, larguraSeg, altura, i < cheios ? cor : ESCURO);
    }
}

// A fonte padrao da Raylib e pixelada em 10px: so usamos 10, 20 e 40
// para ficar nitido. Se nao couber em 20, cai para 10.
inline int fonteQueCabe(const std::string& texto, int fonte, int larguraMax) {
    while (fonte > 10 && MeasureText(texto.c_str(), fonte) > larguraMax) fonte /= 2;
    return fonte;
}

// Texto com quebra de linha automatica. Retorna quantas linhas usou.
inline int desenharTextoQuebrado(const std::string& texto, int x, int y, int larguraMax,
                                 int tamanhoFonte, Color cor, int espacoLinha) {
    std::istringstream palavras(texto);
    std::string palavra, linha;
    int linhas = 0;

    while (palavras >> palavra) {
        std::string teste = linha.empty() ? palavra : linha + " " + palavra;
        if (MeasureText(teste.c_str(), tamanhoFonte) > larguraMax && !linha.empty()) {
            DrawText(linha.c_str(), x, y + linhas * espacoLinha, tamanhoFonte, cor);
            linhas++;
            linha = palavra;
        } else {
            linha = teste;
        }
    }
    if (!linha.empty()) {
        DrawText(linha.c_str(), x, y + linhas * espacoLinha, tamanhoFonte, cor);
        linhas++;
    }
    return linhas;
}

// Xicara de cafe 8x8 (icone da energia)
inline const std::vector<std::string>& figuraCafe() {
    static const std::vector<std::string> xicara = {
        ".W..W...",
        "..W..W..",
        "CCCCCCC.",
        "CCCCCC.C",
        "CCCCCC.C",
        "CCCCCCC.",
        ".CCCCC..",
        "........",
    };
    return xicara;
}

}  // namespace Pixel
