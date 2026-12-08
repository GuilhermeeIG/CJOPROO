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

    static Sound sintetizar(const std::vector<Nota>& notas, float volume);

public:
    // Precisa ser criado DEPOIS de InitAudioDevice()
    Sons();
    ~Sons();

    // Cada som pertence a UM objeto Sons: proibimos copiar (senao seria descarregado 2x)
    Sons(const Sons&) = delete;
    Sons& operator=(const Sons&) = delete;
    void tocar(Id id) const;
    void alternarMudo();
    bool estaMudo() const;
};
