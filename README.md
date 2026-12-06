# Mini Engine — núcleo 2D em C++ com comportamento em Python

Este é um protótipo educativo de engine 2D. C++ é responsável pela janela, desenho e ciclo principal usando raylib. Python é embutido no mesmo processo por pybind11 e define o comportamento de movimento do jogador. A meta desta versão é provar a comunicação entre o motor e um script; ela ainda não é uma engine de produção.

## Antes de começar

Este é o projeto mais avançado da trilha. Você precisa de:

- Python 3.10+ instalado, com arquivos de desenvolvimento disponíveis para a arquitetura escolhida.
- CMake 3.20+.
- Git.
- Compilador C++17: no Windows, Visual Studio / Build Tools com o workload de desenvolvimento desktop C++; no Linux, GCC ou Clang e headers de Python.
- Acesso à internet na primeira configuração, pois CMake baixa raylib e pybind11 via Git.

**Atenção no Windows:** selecionar Python de 64 bits e compilador de 64 bits evita incompatibilidade. Se `find_package(Python3 ... Development)` falhar, o CMake não está encontrando os headers e bibliotecas de desenvolvimento do Python. Isso é uma questão de ambiente, não do script `player.py`.

## Compilar no Windows (PowerShell)

A partir da pasta `mini-engine`:

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
.\build\Release\mini_engine.exe
```

Se o executável ficar em `build\mini_engine.exe` em vez de `build\Release`, execute o caminho informado pelo CMake. No Linux/macOS, a forma típica é `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`, `cmake --build build` e `./build/mini_engine`.

## O que acontece quando executa

1. `main.cpp` abre a janela pelo raylib.
2. `py::scoped_interpreter` inicia o runtime Python dentro do processo C++.
3. O programa adiciona a pasta `scripts` ao caminho de módulos e importa `player.py`.
4. A cada frame, C++ lê as teclas e chama `update(...)` no Python.
5. Python calcula uma nova coordenada e devolve uma tupla `(x, y)`.
6. C++ limita a posição aos limites da tela e desenha o círculo.

Não estamos iniciando um processo Python a cada frame. O interpretador é embutido e permanece ativo durante o loop do jogo.

## Responsabilidade de cada parte

- `CMakeLists.txt`: descreve a compilação e obtém raylib/pybind11.
- `src/main.cpp`: inicialização, loop principal, entradas, chamada Python, renderização e encerramento.
- `scripts/player.py`: lógica de movimento independente da renderização.

## Contrato de comunicação C++ -> Python

C++ chama `update(x, y, delta_time, up, down, left, right, screen_width, screen_height)`. Os valores de entrada são números e booleanos; a saída é uma tupla de dois números, a nova posição. Mude esse contrato conscientemente: se renomear a função ou alterar a ordem dos parâmetros em Python, atualize também a chamada em C++.

## Como testar uma alteração

1. Edite `SPEED` em `scripts/player.py`.
2. Execute novamente o programa e veja o efeito.
3. Edite a normalização diagonal ou as regras de movimento.
4. Acrescente uma função Python para reiniciar a posição ou detectar uma ação.

Alterações em `main.cpp` precisam de recompilação; alterações no script são carregadas na próxima execução, sem recompilar C++.

## Limites e próximos passos

O protótipo tem um único objeto, sem colisões, texturas, áudio, editor de cenas ou sistema de entidades. Uma evolução adequada é adicionar uma classe `GameObject`, depois cenas, colisões e sprites. Não misture tudo em `main.cpp`: extraia módulos quando cada responsabilidade ficar clara.

Se o build falhar, confira primeiro: CMake instalado, compilador C++ disponível, arquitetura do Python, headers de desenvolvimento e conectividade para baixar dependências. A integração C++/Python é sensível a versões e caminhos da instalação.
