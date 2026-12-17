# Estudo de Linguagem C | C Language Study

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

Este repositório reúne os exercícios de laboratório que fiz para aprender **linguagem C, algoritmos e estruturas de dados**. É um treino progressivo: começa no básico da linguagem (tipos, laços, strings) e chega a estruturas de dados e algoritmos de nível intermediário a avançado (heap, ordenação, programação dinâmica e grafos).

Os labs fazem parte de duas disciplinas do **ITA (Instituto Tecnológico de Aeronáutica)**:

- **CES-10, Introdução à Computação:** os fundamentos da linguagem C.
- **CES-11, Algoritmos e Estruturas de Dados:** tipos abstratos de dados, estruturas, algoritmos clássicos e análise de complexidade.

Todo o código dos labs foi escrito por mim, sem ferramentas de IA.

Cada pasta é um exercício, com o código, os arquivos de exemplo (quando há) e um README que explica o sentido do lab, a missão, o que o código faz, o que o lab treina e um destaque técnico, em português e em inglês.

### Os exercícios

| # | Exercício | Disciplina | Principais tópicos |
|---|---|---|---|
| 01 | [Relatório de missão](01-relatorio-de-missao) | CES-10 | tipos primitivos e seus limites, aritmética inteira |
| 02 | [Tradução de DNA em proteína](02-traducao-de-dna-em-proteina) | CES-10 | strings, tabela de consulta, busca de padrão |
| 03 | [Decodificador de mensagem em matriz](03-decodificador-de-mensagem-em-matriz) | CES-10 | alocação dinâmica, ponteiro para ponteiro |
| 04 | [Recursão: índice de estabilidade](04-recursao-indice-de-estabilidade) | CES-10 | recursão, relações de recorrência |
| 05 | [Telemetria de sensores](05-telemetria-de-sensores) | CES-10 | `struct`, `enum`, `union`, arquivos |
| 06 | [Biblioteca de strings, parte 1](06-biblioteca-de-strings-parte-1) | CES-10 | ponteiros, busca linear e binária |
| 07 | [Biblioteca de strings, parte 2](07-biblioteca-de-strings-parte-2) | CES-10 | modularização, janela deslizante |
| 08 | [Fila de prioridade em vetor](08-fila-de-prioridade-em-vetor) | CES-11 | TAD, vetor ordenado, busca binária |
| 09 | [Torre de controle](09-torre-de-controle-lista-encadeada) | CES-11 | lista encadeada, ponteiros |
| 10 | [Produto de matrizes](10-produto-de-matrizes) | CES-11 | otimização recursiva, base da programação dinâmica |
| 11 | [Algoritmos de ordenação](11-algoritmos-de-ordenacao) | CES-11 | Bubble, Quick e Merge Sort, análise experimental |
| 12 | [Estrutura de dados heap](12-estrutura-de-dados-heap) | CES-11 | heap binário, fila de prioridade |
| 13 | [Caminho crítico em grafos](13-caminho-critico-em-grafos) | CES-11 | DFS, ciclos, ordenação topológica, PERT/CPM |

### Como compilar

Os labs de CES-10 são C puro; os de CES-11 seguem o estilo da disciplina e são compilados como C++ (`.cpp`), embora o código seja escrito em C.

```bash
gcc lab02.c -o lab02                                   # um lab de CES-10
gcc main.c ces10_string.c -o programa                  # exercício 07, com módulos
g++ Lab3_igor_braga_weyne_da_cunha.cpp -o lab3         # um lab de CES-11
```

Os programas que leem arquivo procuram a entrada na pasta em que são executados (por exemplo, `entrada6.txt` no exercício 13).

---

<a id="en"></a>
## 🇺🇸 English

This repository gathers the lab exercises I wrote to learn **the C language, algorithms and data structures**. It is a progressive training path: it starts with the basics of the language (types, loops, strings) and reaches intermediate-to-advanced data structures and algorithms (heaps, sorting, dynamic programming and graphs).

The labs belong to two courses at **ITA (Instituto Tecnológico de Aeronáutica, Brazil)**:

- **CES-10, Introduction to Computing:** the fundamentals of C.
- **CES-11, Algorithms and Data Structures:** abstract data types, data structures, classic algorithms and complexity analysis.

All lab code was written by me, without AI tools.

Each folder is one exercise, with the code, sample files (when there are any) and a README explaining the purpose of the lab, the mission, what the code does, what it trains and a technical highlight, in Portuguese and English.

### The exercises

| # | Exercise | Course | Main topics |
|---|---|---|---|
| 01 | [Mission report](01-relatorio-de-missao) | CES-10 | primitive types and their limits, integer arithmetic |
| 02 | [DNA to protein translation](02-traducao-de-dna-em-proteina) | CES-10 | strings, lookup table, pattern search |
| 03 | [Matrix message decoder](03-decodificador-de-mensagem-em-matriz) | CES-10 | dynamic allocation, pointer to pointer |
| 04 | [Recursion: stability index](04-recursao-indice-de-estabilidade) | CES-10 | recursion, recurrence relations |
| 05 | [Sensor telemetry](05-telemetria-de-sensores) | CES-10 | `struct`, `enum`, `union`, files |
| 06 | [String library, part 1](06-biblioteca-de-strings-parte-1) | CES-10 | pointers, linear and binary search |
| 07 | [String library, part 2](07-biblioteca-de-strings-parte-2) | CES-10 | modular code, sliding window |
| 08 | [Priority queue on an array](08-fila-de-prioridade-em-vetor) | CES-11 | ADT, sorted array, binary search |
| 09 | [Control tower](09-torre-de-controle-lista-encadeada) | CES-11 | linked list, pointers |
| 10 | [Matrix chain multiplication](10-produto-de-matrizes) | CES-11 | recursive optimization, basis of dynamic programming |
| 11 | [Sorting algorithms](11-algoritmos-de-ordenacao) | CES-11 | Bubble, Quick and Merge Sort, experimental analysis |
| 12 | [Heap data structure](12-estrutura-de-dados-heap) | CES-11 | binary heap, priority queue |
| 13 | [Critical path on graphs](13-caminho-critico-em-grafos) | CES-11 | DFS, cycles, topological sort, PERT/CPM |

### How to build

The CES-10 labs are plain C; the CES-11 labs follow the course style and are compiled as C++ (`.cpp`), although the code is written in C.

```bash
gcc lab02.c -o lab02                                   # a CES-10 lab
gcc main.c ces10_string.c -o programa                  # exercise 07, with modules
g++ Lab3_igor_braga_weyne_da_cunha.cpp -o lab3         # a CES-11 lab
```

Programs that read files look for their input in the folder they run from (for example, `entrada6.txt` in exercise 13).
