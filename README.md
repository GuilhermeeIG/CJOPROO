# IFSP Duelo de Cartas

Jogo de cartas por turnos em **C++17 + Raylib 5.5**, com visual **2D em pixel-art** desenhado só com código
(nenhuma imagem externa), feito para mostrar os 4 pilares da Programação Orientada a Objetos.
O código foi mantido **o mais simples possível**: são só 5 arquivos (cerca de 800 linhas), todos comentados.

## Como rodar

### Qt Creator
1. **Arquivo > Abrir arquivo ou projeto...** → escolha o `CMakeLists.txt` desta pasta.
2. Deixe marcado o kit **Desktop MinGW (Raylib)** e clique em **Configure Project**.
3. **Ctrl+R** compila e abre o jogo. **F5** roda com o depurador (dá para pôr um ponto de parada em `aplicarEfeito()`).

### Sem programa nenhum
- Dois cliques em **`jogar.bat`** → compila e abre o jogo.
- No terminal (PowerShell): `.\build.bat` (com o `.\` na frente).

## Os arquivos

| Arquivo | Pilar | O que tem |
|---|---|---|
| `Jogador.hpp` | **Encapsulamento** | Vida, escudo, café e efeitos são `private`. Só mudam por métodos (`receberDano`, `curar`, `atordoar`...) |
| `Carta.hpp` | **Abstração** | Classe abstrata `Carta`, com o método virtual puro `aplicarEfeito()` e o desenho da carta |
| `Professores.hpp` | **Herança + Polimorfismo** | Os 4 professores (`ProfManzano`...) herdam de `Carta`, e as 12 cartas herdam do seu professor, cada uma com o seu `override` |
| `Chefes.hpp` | **Herança + Polimorfismo** | `Chefe` herda de `Jogador`, e os 4 chefes herdam de `Chefe`, cada um com o seu `atacar()` |
| `main.cpp` | (Raylib) | Classe `Jogo`: telas, mouse, teclado e desenho. A mão é um `std::vector<std::unique_ptr<Carta>>` |

Hierarquias:
- `Carta` → `ProfManzano` → `FuriaDo1Porcento`
- `Jogador` → `Chefe` → `FalhaDeSegmentacao`

O polimorfismo em uma linha (`main.cpp`):

```cpp
mensagem = carta.aplicarEfeito(aluno, *chefe);   // roda o efeito da carta certa
```

## Teclas

| Tecla | O que faz |
|---|---|
| Mouse | Clica numa carta para jogar |
| ESPAÇO (ou o botão) | Termina o turno |
| ENTER | Começa o jogo / passa de tela |
| ESC | Fecha o jogo |

## Regras

- São **4 chefes** em sequência. O aluno começa com **2000 de vida**, e ela **continua** de uma luta para a outra.
- Todo turno: **3 cafés** e a mão é completada até **5 cartas** (sorteadas entre as 12).
- Cada carta custa café. Sem café suficiente, a carta fica escura.
- O escudo dura até o ataque do chefe.
- Venceu um chefe: **+600 de vida** e vem o próximo.

| Chefe | Vida | O que faz |
|---|---|---|
| Bug de Compilação | 1400 | Bate 200; a cada 3 turnos dá um "erro fatal" de 400 |
| Falha de Segmentação | 1800 | Bate 380, mas 30% das vezes **trava** e perde a vez |
| Vazamento de Memória | 2000 | Começa fraco e o ataque cresce +60 a cada turno |
| A Prova Final | 2800 | Bate 300. Com metade da vida: **TEMPO ACABANDO**, fica laranja e bate 500 |

A lista das cartas está em `CARTAS.txt`.

## Relatório e capturas de tela

- **`Projeto Final - Qt Creator.pdf`**: relatório do projeto, nas normas da ABNT.
- `docs/capturas/`: capturas de tela do jogo e do projeto no Qt Creator, usadas no relatório.
- `docs/relatorio/`: fonte do relatório (`relatorio.html`) e o script que gera o PDF (`python gerar_pdf.py`, usa o Google Chrome).

## Autor

Luiz Guilherme dos Santos (CJ302492X) – Curso Superior de Tecnologia em Análise e Desenvolvimento de Sistemas,
IFSP Câmpus Campos do Jordão. Disciplina de Programação Orientada a Objetos, Prof. Paulo.

A pasta `raylib/` contém a biblioteca [Raylib 5.5](https://www.raylib.com/) (licença zlib/libpng), distribuída aqui
apenas para facilitar a compilação.

## Compilar na mão (g++ / MinGW)

```bat
g++ main.cpp -o DueloDeCartas.exe -std=c++17 -O2 -Wall -Wextra -Wno-unused-parameter -Iraylib/include -Lraylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm -static -static-libgcc -static-libstdc++ -mwindows
```

O `.exe` gerado roda em outro PC sem instalar nada.
