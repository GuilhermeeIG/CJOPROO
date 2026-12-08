cmake_minimum_required(VERSION 3.20)
project(DueloDeCartas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Cada classe tem o seu .h (declaracao) e o seu .cpp (implementacao)
add_executable(DueloDeCartas
    main.cpp
    Jogo.h          Jogo.cpp
    Jogador.h       Jogador.cpp
    Carta.h         Carta.cpp
    Professores.h   Professores.cpp
    Cartas.h        Cartas.cpp
    Inimigos.h      Inimigos.cpp
    Reliquias.h     Reliquias.cpp
    Baralho.h       Baralho.cpp
    Efeitos.h       Efeitos.cpp
    Sons.h          Sons.cpp
    Pixel.h         Pixel.cpp
    RaioX.h         RaioX.cpp
)

target_compile_options(DueloDeCartas PRIVATE -Wall -Wextra)

# Raylib pre-compilada que esta na pasta ./raylib do projeto
target_include_directories(DueloDeCartas PRIVATE ${CMAKE_SOURCE_DIR}/raylib/include)
target_link_libraries(DueloDeCartas PRIVATE
    ${CMAKE_SOURCE_DIR}/raylib/lib/libraylib.a
    opengl32 gdi32 winmm
)

# Executavel independente (nao precisa de DLLs do MinGW para rodar)
target_link_options(DueloDeCartas PRIVATE -static -static-libgcc -static-libstdc++)
