// =========================================================
// IFSP Duelo de Cartas
// C++23 + Raylib — trabalho de POO (Abstracao, Heranca,
// Polimorfismo e Encapsulamento). Jogo de cartas 2D em pixel-art,
// desenhado e "tocado" so com codigo (sem imagens nem audios).
// =========================================================
#include <raylib.h>

#include "Inimigos.h"
#include "Jogo.h"
#include "Pixel.h"

// Icone da janela gerado a partir da figura do Bug (sem arquivo de imagem)
void definirIconeDaJanela() {
    BugDeCompilacao bug;
    const auto& figura = bug.getFigura(0);
    Image icone = GenImageColor(32, 32, BLANK);
    for (size_t linha = 0; linha < figura.size(); linha++) {
        for (size_t col = 0; col < figura[linha].size(); col++) {
            Color cor = Pixel::corDoPixel(figura[linha][col]);
            if (cor.a > 0) ImageDrawRectangle(&icone, (int)col * 2, 4 + (int)linha * 2, 2, 2, cor);
        }
    }
    SetWindowIcon(icone);
    UnloadImage(icone);
}

int main() {
    InitWindow(LARGURA_TELA, ALTURA_TELA, "IFSP Duelo de Cartas");
    definirIconeDaJanela();
    InitAudioDevice();
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);  // ESC volta de tela em vez de fechar o jogo

    {
        Jogo jogo;
        while (!WindowShouldClose() && !jogo.querSair()) {
            jogo.atualizar();
            jogo.desenhar();
        }
    }  // o Jogo (e os sons dele) e destruido ANTES de fechar o audio

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
