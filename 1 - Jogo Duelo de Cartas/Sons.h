#pragma once

#include <raylib.h>

#include <algorithm>
#include <cmath>
#include <vector>

// =========================================================
// SONS 8-BIT gerados no proprio codigo (sintese), sem nenhum
// arquivo de audio. Cada som e uma sequencia de "notas":
// onda quadrada, triangular ou ruido, com a frequencia
// deslizando do inicio ao fim e volume caindo (envelope).
// =========================================================
class Sons {
public:
    enum Id {
        Clique, JogarCarta, DanoChefe, DanoAluno, Cura, Escudo, Atordoar, Erro,
        ChefeDerrotado, Recompensa, VitoriaFinal, Derrota, Fase2, TOTAL
    };

private:
    enum Onda { QUADRADA, TRIANGULO, RUIDO };
    struct Nota {
        float freqInicio, freqFim, duracao;
        Onda onda;
    };

    Sound sons[TOTAL] = {};
    bool pronto = false;
    bool mudo = false;

    // Cria um som a partir de notas, sem arquivo de audio.
    // Para cada nota gera 22050 amostras por segundo da onda escolhida,
    // com a frequencia deslizando do inicio ao fim e o volume caindo (envelope).
    static Sound sintetizar(const std::vector<Nota>& notas, float volume);

public:
    // Construtor: cria todos os sons do jogo, um por um.
    // Precisa ser criado DEPOIS de InitAudioDevice().
    Sons();

    // Destrutor: libera os sons da memoria quando o objeto Sons e destruido.
    ~Sons();

    // Cada som pertence a UM objeto Sons: proibimos copiar (senao seria descarregado 2x)
    Sons(const Sons&) = delete;
    Sons& operator=(const Sons&) = delete;

    // Toca um som (se o audio estiver funcionando e o jogo nao estiver mudo).
    void tocar(Id id) const;

    // Liga e desliga o som (tecla M).
    void alternarMudo();

    // Verdadeiro se o som esta desligado.
    bool estaMudo() const;
};
