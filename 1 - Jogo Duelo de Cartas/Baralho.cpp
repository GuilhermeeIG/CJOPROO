// =========================================================
// Baralho.cpp: as 3 pilhas de cartas (compra, mao e descarte).
// As cartas mudam de pilha com std::move, sem copiar.
// =========================================================
#include "Baralho.h"

// Embaralha a pilha de compra (std::ranges::shuffle, do C++20).
void Baralho::embaralhar() { std::ranges::shuffle(pilhaCompra, rng); }

// Construtor: recebe as cartas (com std::move, sem copiar) e ja embaralha.
// rng e o gerador de numeros aleatorios usado no embaralhamento.
Baralho::Baralho(std::vector<std::unique_ptr<Carta>> cartas)
    : pilhaCompra(std::move(cartas)), rng(std::random_device{}()) {
    embaralhar();
}

// Compra 1 carta: move da pilha de compra para a mao.
// Se a pilha acabou, o descarte volta para a pilha e e embaralhado.
// Devolve false se a mao esta cheia ou se nao sobrou carta nenhuma.
bool Baralho::comprar() {
    // Mao cheia (8 cartas): nao compra
    if (mao.size() >= MAO_MAXIMA) return false;
    // Pilha vazia: o descarte volta para a pilha e e embaralhado
    if (pilhaCompra.empty()) {
        if (descarte.empty()) return false;
        for (auto& c : descarte) pilhaCompra.push_back(std::move(c));
        descarte.clear();
        embaralhar();
    }
    // Pega a carta de cima da pilha (std::move: so troca o dono, nao copia)
    mao.push_back(std::move(pilhaCompra.back()));
    pilhaCompra.pop_back();
    return true;
}

// Compra varias cartas (chama o comprar() de 1 carta varias vezes).
void Baralho::comprar(int quantidade) {
    for (int i = 0; i < quantidade; i++) comprar();
}

// Compra ate a mao ficar com o tamanho pedido (comeco do turno: 5 cartas).
void Baralho::comprarAte(size_t tamanhoMao) {
    while (mao.size() < tamanhoMao && comprar()) {}
}

// Carta jogada: sai da mao e vai para o descarte (std::move: so muda de dono).
void Baralho::descartarDaMao(size_t indice) {
    descarte.push_back(std::move(mao[indice]));
    mao.erase(mao.begin() + indice);
}

// Carta exaurida: sai da mao e e destruida (o Aviso some de vez).
// O unique_ptr libera a memoria sozinho.
void Baralho::exaurirDaMao(size_t indice) { mao.erase(mao.begin() + indice); }

// Coloca uma carta no descarte (o Bug usa para enfiar Avisos).
void Baralho::adicionarAoDescarte(std::unique_ptr<Carta> carta) { descarte.push_back(std::move(carta)); }

// Coloca uma carta na pilha de compra e embaralha (recompensas e Avisos da Prova).
void Baralho::adicionarNaCompra(std::unique_ptr<Carta> carta) {
    pilhaCompra.push_back(std::move(carta));
    embaralhar();
}

// Fim da luta: apaga todos os Avisos das 3 pilhas (std::erase_if).
void Baralho::removerMaldicoes() {
    // Funcao lambda que responde "esta carta e um Aviso?"
    auto ehMaldicao = [](const std::unique_ptr<Carta>& c) { return c->ehMaldicao(); };
    for (auto* pilha : {&pilhaCompra, &mao, &descarte}) {
        std::erase_if(*pilha, ehMaldicao);  // C++20
    }
}

// Comeco de cada luta: junta a mao e o descarte de volta na pilha e embaralha.
void Baralho::reiniciar() {
    for (auto& c : mao) pilhaCompra.push_back(std::move(c));
    for (auto& c : descarte) pilhaCompra.push_back(std::move(c));
    mao.clear();
    descarte.clear();
    embaralhar();
}

// Devolve a mao para o Jogo desenhar (referencia const: so leitura).
const std::vector<std::unique_ptr<Carta>>& Baralho::getMao() const { return mao; }

// Quantas cartas tem na pilha de compra.
size_t Baralho::tamanhoCompra() const { return pilhaCompra.size(); }

// Quantas cartas tem no descarte.
size_t Baralho::tamanhoDescarte() const { return descarte.size(); }

// Total de cartas do baralho (pilha + mao + descarte).
size_t Baralho::tamanhoTotal() const { return pilhaCompra.size() + mao.size() + descarte.size(); }
