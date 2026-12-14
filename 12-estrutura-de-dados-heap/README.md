# CES-11 · Lab 5: Agenda com Heap | Planner with a Heap

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-11, Algoritmos e Estruturas de Dados (ITA)  
> **Linguagem:** C (no estilo da disciplina, compilado como `.cpp`)  
> **Tópicos:** heap binário de máximo, árvore binária completa em vetor, fila de prioridade, invariantes

### Sentido do lab
Refazer a agenda do Lab 1 trocando só a estrutura por dentro: a fila de prioridade passa de vetor ordenado para **heap**. É a prova prática de que um TAD bem definido permite mudar a implementação sem mudar quem o usa. Mostra conhecimento geral da estrutura de dados heap e de como implementá-la como um TAD.

### A missão
A mesma agenda do Lab 1: tarefas com prioridade, capacidade máxima, comandos `NOVA`, `PROXIMA` e `FIM`, avisos de agenda cheia ou vazia, e a lista do que fica para o dia seguinte em ordem de prioridade. A diferença é a estrutura de dados que sustenta as operações. O programa principal e a interface do TAD vieram do modelo do professor; a implementação do heap (`Inserir` e `RemoverMax`) é minha.

### O que o código faz
- Guarda a árvore binária completa num vetor a partir da posição 1: o pai de `i` está em `i/2`, e os filhos em `2i` e `2i+1`.
- `Inserir` põe o novo elemento no fim e o faz **subir**, trocando com o pai enquanto for maior (*sift-up*).
- `RemoverMax` põe o último elemento na raiz e o faz **descer**, trocando sempre com o maior dos filhos, até a propriedade de heap voltar a valer (*sift-down*).
- `ConsultarMax` só lê a raiz, em O(1).

### O que o lab treina
- Heap e sua invariante (todo pai é maior ou igual aos filhos)
- Representar uma árvore em vetor, sem ponteiros
- Operações de subida e descida
- Trocar a implementação de um TAD mantendo a interface

### Destaque técnico

| Operação | Vetor ordenado (Lab 1) | Heap (Lab 5) |
|---|---|---|
| Inserir | O(n) | O(log n) |
| Consultar máximo | O(1) | O(1) |
| Remover máximo | O(1) | O(log n) |

Com o heap, nenhuma operação passa de O(log n). Por isso ele é a estrutura padrão para filas de prioridade em escalonadores, simulações e algoritmos de grafos como o de Dijkstra.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-11, Algorithms and Data Structures (ITA, Brazil)  
> **Language:** C (course style, compiled as `.cpp`)  
> **Topics:** binary max-heap, complete binary tree in an array, priority queue, invariants

### Purpose of the lab
Rebuilding the Lab 1 planner while changing only the structure inside: the priority queue goes from a sorted array to a **heap**. It is practical proof that a well-defined ADT lets you swap the implementation without changing the code that uses it. It shows general knowledge of the heap data structure and of how to implement it as an ADT.

### The mission
The same planner as Lab 1: tasks with priorities, a maximum capacity, `NOVA`, `PROXIMA` and `FIM` commands, full and empty warnings, and the list of tasks left for the next day in priority order. The difference is the data structure behind the operations. The main program and the ADT interface came from the professor's template; the heap implementation (`Inserir` and `RemoverMax`) is mine.

### What the code does
- Stores the complete binary tree in an array starting at index 1: the parent of `i` is at `i/2`, and its children at `2i` and `2i+1`.
- `Inserir` places the new element at the end and moves it **up**, swapping with its parent while it is larger (*sift-up*).
- `RemoverMax` moves the last element to the root and pushes it **down**, always swapping with the larger child, until the heap property holds again (*sift-down*).
- `ConsultarMax` only reads the root, in O(1).

### What the lab trains
- Heaps and their invariant (every parent is greater than or equal to its children)
- Representing a tree in an array, with no pointers
- Sift-up and sift-down operations
- Swapping an ADT's implementation while keeping its interface

### Technical highlight

| Operation | Sorted array (Lab 1) | Heap (Lab 5) |
|---|---|---|
| Insert | O(n) | O(log n) |
| Peek max | O(1) | O(1) |
| Remove max | O(1) | O(log n) |

With a heap, no operation costs more than O(log n). That is why it is the standard structure for priority queues in schedulers, simulations and graph algorithms such as Dijkstra's.
