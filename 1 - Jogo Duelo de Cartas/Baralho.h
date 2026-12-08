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

    // Embaralha a pilha de compra (std::ranges::shuffle, do C++20).
    void embaralhar();  // ranges (C++20): passa o vector inteiro

public:
    static constexpr size_t MAO_MAXIMA = 8;

    // Construtor: recebe as cartas (com std::move, sem copiar) e ja embaralha.
    // rng e o gerador de numeros aleatorios usado no embaralhamento.
    explicit Baralho(std::vector<std::unique_ptr<Carta>> cartas);

    // Compra 1 carta: move da pilha de compra para a mao.
    // Se a pilha acabou, o descarte volta para a pilha e e embaralhado.
    // Devolve false se a mao esta cheia ou se nao sobrou carta nenhuma.
    bool comprar();
    void comprar(int quantidade);

    // Compra ate a mao ficar com o tamanho pedido (comeco do turno: 5 cartas).
    void comprarAte(size_t tamanhoMao);

    // Carta jogada: sai da mao e vai para o descarte (std::move: so muda de dono).
    void descartarDaMao(size_t indice);

    // Carta exaurida: sai da mao e e destruida (o Aviso some de vez).
    // O unique_ptr libera a memoria sozinho.
    void exaurirDaMao(size_t indice);

    // Coloca uma carta no descarte (o Bug usa para enfiar Avisos).
    void adicionarAoDescarte(std::unique_ptr<Carta> carta);

    // Coloca uma carta na pilha de compra e embaralha (recompensas e Avisos da Prova).
    void adicionarNaCompra(std::unique_ptr<Carta> carta);

    // Fim da luta: apaga todos os Avisos das 3 pilhas (std::erase_if).
    void removerMaldicoes();

    // Comeco de cada luta: junta a mao e o descarte de volta na pilha e embaralha.
    void reiniciar();

    // Devolve a mao para o Jogo desenhar (referencia const: so leitura).
    const std::vector<std::unique_ptr<Carta>>& getMao() const;

    // Quantas cartas tem na pilha de compra.
    size_t tamanhoCompra() const;

    // Quantas cartas tem no descarte.
    size_t tamanhoDescarte() const;

    // Total de cartas do baralho (pilha + mao + descarte).
    size_t tamanhoTotal() const;
};
