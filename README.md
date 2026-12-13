# Otimização Combinatória


Implementações em C++ para o Problema do Caixeiro Viajante (TSP) para a disciplina de Otimização Combinatória, organizadas em três abordagens distintas:

1. **`branch-and-bound-combinatorio`**: *Branch-and-Bound* com relaxação do problema de atribuição (algoritmo húngaro).
2. **`relaxacao-lagrangeana`**: *Branch-and-Bound* com relaxação lagrangeana via *1-tree*, algoritmo de Kruskal e atualização por subgradiente.
3. **`branch-and-cut`**: *Branch-and-Cut* para o TSP simétrico (STSP) utilizando IBM ILOG CPLEX (`ilocplex` / Concert) e callbacks de ramificação, cortes fracionários (*Max-Back* e *Min-Cut*) e *lazy constraints*.

---

## Pré-requisitos

### Pastas 1 e 2 (`branch-and-bound-combinatorio` e `relaxacao-lagrangeana`)
- Compilador **`g++`** em ambiente de 64 bits (`-m64`), com suporte a `-std=c++0x` (ex.: MinGW-w64 / MSYS2 no Windows).
- Utilitário **`make`** (`mingw32-make`).
- Headers e implementações locais em `src/` (como `Data.h`, `hungarian.h` na pasta 1 e `Data.h`, `Kruskal.h` na pasta 2).

### Pasta 3 (`branch-and-cut`) — Por que exige `nmake` em vez de `make`
- A pasta `branch-and-cut` não utiliza `g++` nem `make`: seu `makefile` é configurado para o compilador MSVC (**`cl`**) e o utilitário **`nmake`** do Visual Studio / Build Tools for Visual Studio, linkando bibliotecas estáticas do **IBM ILOG CPLEX Optimization Studio** (`ilocplex.lib`, `cplex2220.lib`, `concert.lib`) e bibliotecas do Windows (`ws2_32.lib`, `psapi.lib`).
- Por isso, o comando `make` não funciona diretamente nesse diretório; é necessário executar o `nmake` a partir de um **Developer Command Prompt / Native Tools Command Prompt for VS** (ou com o ambiente MSVC carregado).
- Verifique também no makefile os caminhos e variáveis:
  - `CPLEX_STUDIO_DIR` (padrão: `C:\PROGRA~1\IBM\ILOG\CPLEX_Studio222`).
  - `SYSTEM` (padrão: `x64_windows_msvc14` — ajuste se a pasta em `cplex\lib\` for outra, como `x64_windows_msvc17`).
  - `LIBFORMAT` (padrão: `stat_mda`).

---

## Padrão Geral de Execução

Em todas as pastas, a execução deve seguir o padrão:

```bat
<executável> instances/<nome da instância> <solução ótima>
