#include "Baralho.h"

void Baralho::embaralhar() { std::ranges::shuffle(pilhaCompra, rng); }

Baralho::Baralho(std::vector<std::unique_ptr<Carta>> cartas)
    : pilhaCompra(std::move(cartas)), rng(std::random_device{}()) {
    embaralhar();
}

// Compra 1 carta. Se a pilha acabou, o descarte vira a nova pilha (embaralhada).
bool Baralho::comprar() {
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

void Baralho::comprar(int quantidade) {
    for (int i = 0; i < quantidade; i++) comprar();
}

void Baralho::comprarAte(size_t tamanhoMao) {
    while (mao.size() < tamanhoMao && comprar()) {}
}

// Carta jogada sai da mao e vai para o descarte
void Baralho::descartarDaMao(size_t indice) {
    descarte.push_back(std::move(mao[indice]));
    mao.erase(mao.begin() + indice);
}

// Carta "exaurida": sai da mao e e destruida (unique_ptr libera a memoria)
void Baralho::exaurirDaMao(size_t indice) { mao.erase(mao.begin() + indice); }

// Cartas que os chefes enfiam no seu baralho (Aviso)
void Baralho::adicionarAoDescarte(std::unique_ptr<Carta> carta) { descarte.push_back(std::move(carta)); }

void Baralho::adicionarNaCompra(std::unique_ptr<Carta> carta) {
    pilhaCompra.push_back(std::move(carta));
    embaralhar();
}

// Fim da luta: os Avisos somem do baralho
void Baralho::removerMaldicoes() {
    auto ehMaldicao = [](const std::unique_ptr<Carta>& c) { return c->ehMaldicao(); };
    for (auto* pilha : {&pilhaCompra, &mao, &descarte}) {
        std::erase_if(*pilha, ehMaldicao);  // C++20
    }
}

// Junta tudo de volta e embaralha (comeco de cada luta)
void Baralho::reiniciar() {
    for (auto& c : mao) pilhaCompra.push_back(std::move(c));
    for (auto& c : descarte) pilhaCompra.push_back(std::move(c));
    mao.clear();
    descarte.clear();
    embaralhar();
}

const std::vector<std::unique_ptr<Carta>>& Baralho::getMao() const { return mao; }

size_t Baralho::tamanhoCompra() const { return pilhaCompra.size(); }

size_t Baralho::tamanhoDescarte() const { return descarte.size(); }

size_t Baralho::tamanhoTotal() const { return pilhaCompra.size() + mao.size() + descarte.size(); }
