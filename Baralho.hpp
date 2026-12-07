#pragma once

#include <algorithm>
#include <memory>
#include <random>
#include <vector>

#include "Carta.hpp"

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

    void embaralhar() { std::shuffle(pilhaCompra.begin(), pilhaCompra.end(), rng); }

public:
    static constexpr size_t MAO_MAXIMA = 8;

    explicit Baralho(std::vector<std::unique_ptr<Carta>> cartas)
        : pilhaCompra(std::move(cartas)), rng(std::random_device{}()) {
        embaralhar();
    }

    // Compra 1 carta. Se a pilha acabou, o descarte vira a nova pilha (embaralhada).
    bool comprar() {
        if (mao.size() >= MAO_MAXIMA) return false;
        if (pilhaCompra.empty()) {
            if (descarte.empty()) return false;
            for (auto& c : descarte) pilhaCompra.push_back(std::move(c));
            descarte.clear();
            embaralhar();
        }
        mao.push_back(std::move(pilhaCompra.back()));
        pilhaCompra.pop_back();
        return true;
    }

    void comprar(int quantidade) {
        for (int i = 0; i < quantidade; i++) comprar();
    }

    void comprarAte(size_t tamanhoMao) {
        while (mao.size() < tamanhoMao && comprar()) {}
    }

    // Carta jogada sai da mao e vai para o descarte
    void descartarDaMao(size_t indice) {
        descarte.push_back(std::move(mao[indice]));
        mao.erase(mao.begin() + indice);
    }

    // Carta "exaurida": sai da mao e e destruida (unique_ptr libera a memoria)
    void exaurirDaMao(size_t indice) { mao.erase(mao.begin() + indice); }

    // Cartas que os chefes enfiam no seu baralho (Aviso)
    void adicionarAoDescarte(std::unique_ptr<Carta> carta) { descarte.push_back(std::move(carta)); }
    void adicionarNaCompra(std::unique_ptr<Carta> carta) {
        pilhaCompra.push_back(std::move(carta));
        embaralhar();
    }

    // Fim da luta: os Avisos somem do baralho
    void removerMaldicoes() {
        auto ehMaldicao = [](const std::unique_ptr<Carta>& c) { return c->ehMaldicao(); };
        for (auto* pilha : {&pilhaCompra, &mao, &descarte}) {
            pilha->erase(std::remove_if(pilha->begin(), pilha->end(), ehMaldicao), pilha->end());
        }
    }

    // Junta tudo de volta e embaralha (comeco de cada luta)
    void reiniciar() {
        for (auto& c : mao) pilhaCompra.push_back(std::move(c));
        for (auto& c : descarte) pilhaCompra.push_back(std::move(c));
        mao.clear();
        descarte.clear();
        embaralhar();
    }

    const std::vector<std::unique_ptr<Carta>>& getMao() const { return mao; }
    size_t tamanhoCompra() const { return pilhaCompra.size(); }
    size_t tamanhoDescarte() const { return descarte.size(); }
    size_t tamanhoTotal() const { return pilhaCompra.size() + mao.size() + descarte.size(); }
};
