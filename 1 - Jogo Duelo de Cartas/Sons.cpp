// =========================================================
// Sons.cpp: os sons 8-bit, gerados por matematica (sem arquivo de audio).
// =========================================================
#include "Sons.h"

// Cria um som a partir de notas, sem arquivo de audio.
// Para cada nota gera 22050 amostras por segundo da onda escolhida,
// com a frequencia deslizando do inicio ao fim e o volume caindo (envelope).
Sound Sons::sintetizar(const std::vector<Nota>& notas, float volume) {
    // 22050 amostras por segundo (qualidade de video game antigo)
    const int taxa = 22050;
    std::vector<short> amostras;
    float fase = 0, ruido = 0, contadorRuido = 0;
    unsigned int semente = 12345;

    for (const Nota& n : notas) {
        int total = (int)(n.duracao * taxa);
        for (int i = 0; i < total; i++) {
            float p = (float)i / total;
            float freq = n.freqInicio + (n.freqFim - n.freqInicio) * p;
            // fase = em que ponto da onda estamos (de 0 a 1)
            fase += freq / taxa;
            fase -= std::floor(fase);

            float v;
            // Valor da onda neste instante (entre -1 e 1)
            if (n.onda == QUADRADA) {
                v = fase < 0.5f ? 1.0f : -1.0f;
            } else if (n.onda == TRIANGULO) {
                v = 4.0f * std::fabs(fase - 0.5f) - 1.0f;
            } else {  // ruido "segurado" na frequencia da nota (som de explosao retro)
                contadorRuido += freq / taxa;
                if (contadorRuido >= 1) {
                    contadorRuido -= 1;
                    semente = semente * 1103515245u + 12345u;
                    ruido = ((semente >> 16) & 0x7FFF) / 16383.5f - 1.0f;
                }
                v = ruido;
            }
            // Envelope: o volume sobe rapido no comeco e cai ate o fim da nota
            float ataque = std::min(1.0f, i / (0.004f * taxa));
            float envelope = ataque * (1.0f - p);
            amostras.push_back((short)(v * envelope * volume * 32000));
        }
    }

    // Monta a onda no formato da Raylib e transforma em Sound
    Wave onda = {};
    onda.frameCount = (unsigned int)amostras.size();
    onda.sampleRate = taxa;
    onda.sampleSize = 16;
    onda.channels = 1;
    onda.data = amostras.data();
    return LoadSoundFromWave(onda);  // a Raylib copia os dados
}

// Construtor: cria todos os sons do jogo, um por um.
// Precisa ser criado DEPOIS de InitAudioDevice().
Sons::Sons() {
    pronto = IsAudioDeviceReady();
    if (!pronto) return;  // PC sem placa de som: o jogo roda mudo

    // Cada som: lista de notas {frequencia inicial, frequencia final, duracao, onda}, volume
    sons[Clique]     = sintetizar({{880, 880, 0.04f, QUADRADA}}, 0.15f);
    sons[JogarCarta] = sintetizar({{400, 900, 0.07f, QUADRADA}}, 0.15f);
    sons[DanoChefe]  = sintetizar({{5000, 600, 0.18f, RUIDO}}, 0.35f);
    sons[DanoAluno]  = sintetizar({{180, 90, 0.22f, QUADRADA}}, 0.25f);
    sons[Cura]       = sintetizar({{523, 523, 0.06f, TRIANGULO}, {659, 659, 0.06f, TRIANGULO},
                                   {784, 784, 0.06f, TRIANGULO}, {1046, 1046, 0.12f, TRIANGULO}}, 0.4f);
    sons[Escudo]     = sintetizar({{200, 500, 0.12f, TRIANGULO}, {500, 500, 0.1f, TRIANGULO}}, 0.4f);
    sons[Atordoar]   = sintetizar({{1400, 600, 0.08f, QUADRADA}, {1400, 600, 0.08f, QUADRADA},
                                   {1400, 600, 0.08f, QUADRADA}}, 0.12f);
    sons[Erro]       = sintetizar({{160, 160, 0.08f, QUADRADA}, {120, 120, 0.12f, QUADRADA}}, 0.2f);
    sons[ChefeDerrotado] = sintetizar({{6000, 200, 0.7f, RUIDO}}, 0.4f);
    sons[Recompensa] = sintetizar({{523, 523, 0.08f, QUADRADA}, {659, 659, 0.08f, QUADRADA},
                                   {784, 784, 0.08f, QUADRADA}, {1046, 1046, 0.25f, QUADRADA}}, 0.15f);
    sons[VitoriaFinal] = sintetizar({{523, 523, 0.12f, QUADRADA}, {523, 523, 0.12f, QUADRADA},
                                     {784, 784, 0.12f, QUADRADA}, {1046, 1046, 0.3f, QUADRADA},
                                     {784, 784, 0.12f, QUADRADA}, {1046, 1046, 0.6f, QUADRADA}}, 0.15f);
    sons[Derrota]    = sintetizar({{392, 392, 0.18f, QUADRADA}, {330, 330, 0.18f, QUADRADA},
                                   {262, 262, 0.18f, QUADRADA}, {196, 98, 0.6f, QUADRADA}}, 0.18f);
    sons[Fase2]      = sintetizar({{80, 320, 0.3f, QUADRADA}, {80, 320, 0.3f, QUADRADA},
                                   {80, 640, 0.4f, QUADRADA}}, 0.2f);
}

// Destrutor: libera os sons da memoria quando o objeto Sons e destruido.
Sons::~Sons() {
    if (!pronto) return;
    for (Sound& s : sons) UnloadSound(s);
}

// Toca um som (se o audio estiver funcionando e o jogo nao estiver mudo).
void Sons::tocar(Id id) const {
    if (pronto && !mudo) PlaySound(sons[id]);
}

// Liga e desliga o som (tecla M).
void Sons::alternarMudo() { mudo = !mudo; }

// Verdadeiro se o som esta desligado.
bool Sons::estaMudo() const { return mudo; }
