#pragma once

#include <algorithm>
#include <memory>
#include <random>
#include <vector>

#include "Carta.h"

// =========================================================
// Baralho: controla as 3 pilhas do jogo de cartas.
//   pilhaCompra -> mao -> descarte -> (embaralha) -> pilhaCompra
// As cartas sao unique_ptr: cada carta tem UM dono por vez e
// "muda de pilha" com std::move, sem copia e sem vazamento.
// =========================================================
class Baralho {
private:
    std::vector<std::unique_ptr<Carta>> pilhaCompra;
    std::vector<std::unique_ptr<Carta>> mao;
    std::vector<std::unique_ptr<Carta>> descarte;
    std::mt19937 rng;

    void embaralhar();  // ranges (C++20): passa o vector inteiro

public:
    static constexpr size_t MAO_MAXIMA = 8;

    explicit Baralho(std::vector<std::unique_ptr<Carta>> cartas);

    // Compra 1 carta. Se a pilha acabou, o descarte vira a nova pilha (embaralhada).
    bool comprar();
    void comprar(int quantidade);
    void comprarAte(size_t tamanhoMao);

    // Carta jogada sai da mao e vai para o descarte
    void descartarDaMao(size_t indice);

    // Carta "exaurida": sai da mao e e destruida (unique_ptr libera a memoria)
    void exaurirDaMao(size_t indice);

    // Cartas que os chefes enfiam no seu baralho (Aviso)
    void adicionarAoDescarte(std::unique_ptr<Carta> carta);
    void adicionarNaCompra(std::unique_ptr<Carta> carta);

    // Fim da luta: os Avisos somem do baralho
    void removerMaldicoes();

    // Junta tudo de volta e embaralha (comeco de cada luta)
    void reiniciar();
    const std::vector<std::unique_ptr<Carta>>& getMao() const;
    size_t tamanhoCompra() const;
    size_t tamanhoDescarte() const;
    size_t tamanhoTotal() const;
};
