# CES-11 · Lab 1: Agenda com Fila de Prioridade em Vetor | Priority-Queue Planner on a Sorted Array

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-11, Algoritmos e Estruturas de Dados (ITA)  
> **Linguagem:** C (no estilo da disciplina, compilado como `.cpp`)  
> **Tópicos:** tipo abstrato de dados (TAD), fila de prioridade, vetor ordenado, busca binária

### Sentido do lab
Abrir a disciplina de estruturas de dados com a ideia de **TAD**: o programa principal usa operações (inserir, consultar, remover) sem saber como os dados estão guardados por dentro. Este lab faz a primeira implementação; o Lab 5 refaz a mesma agenda com um heap. Mostra conhecimento geral de filas de prioridade e de como implementá-las como um TAD.

### A missão
Uma agenda recebe tarefas com prioridade de 1 a 99 e tem capacidade máxima lida do arquivo. Os comandos são:
- `NOVA`: inserir uma tarefa (com aviso de erro se a agenda estiver cheia);
- `PROXIMA`: atender e retirar a tarefa de maior prioridade (com aviso se estiver vazia);
- `FIM`: encerrar o dia e listar, por prioridade, as tarefas que ficam para o dia seguinte.

### O que o código faz
- O TAD `fila` guarda um vetor alocado dinamicamente, a quantidade e a capacidade. O vetor usa as posições 1 a n.
- `Inserir` acha a posição certa por **busca binária** e desloca os elementos maiores uma casa para a direita, mantendo o vetor sempre em ordem crescente.
- Como a maior prioridade fica na última posição, `ConsultarMax` e `RemoverMax` custam O(1): remover é só diminuir a quantidade.
- Os comandos do arquivo viram um `enum` e são tratados num `switch`; a saída vai para arquivo.

### O que o lab treina
- Projeto de um TAD com interface completa (`Inicializar`, `Finalizar`, `Inserir`, `ConsultarMax`, `RemoverMax`, `FilaVazia`, `FilaCheia`)
- Separar o uso da estrutura da sua implementação
- Busca binária para posição de inserção
- Alocação dinâmica e leitura de arquivo com cabeçalho

### Destaque técnico
A busca binária acha a posição em O(log n), mas o deslocamento ainda custa O(n) por inserção; em troca, consultar e remover o máximo é O(1). Esse equilíbrio é exatamente o que o Lab 5 melhora com o heap, que deixa inserir e remover em O(log n).

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-11, Algorithms and Data Structures (ITA, Brazil)  
> **Language:** C (course style, compiled as `.cpp`)  
> **Topics:** abstract data type (ADT), priority queue, sorted array, binary search

### Purpose of the lab
Opening the data structures course with the idea of an **ADT**: the main program uses operations (insert, peek, remove) without knowing how the data is stored inside. This lab is the first implementation; Lab 5 rebuilds the same planner with a heap. It shows general knowledge of priority queues and of how to implement them as an ADT.

### The mission
A task planner receives tasks with priorities from 1 to 99 and has a maximum capacity read from the input file. The commands are:
- `NOVA` (new): insert a task (with an error message if the planner is full);
- `PROXIMA` (next): serve and remove the highest-priority task (with a warning if empty);
- `FIM` (end): close the day and list, by priority, the tasks left for the next day.

### What the code does
- The `fila` ADT holds a dynamically allocated array, the count and the capacity. The array uses positions 1 to n.
- `Inserir` finds the right position with **binary search** and shifts the larger elements one slot right, keeping the array sorted in ascending order.
- Since the highest priority sits in the last position, `ConsultarMax` and `RemoverMax` cost O(1): removing just decrements the count.
- Commands from the file become an `enum` handled in a `switch`; output goes to a file.

### What the lab trains
- Designing an ADT with a full interface (`Inicializar`, `Finalizar`, `Inserir`, `ConsultarMax`, `RemoverMax`, `FilaVazia`, `FilaCheia`)
- Keeping the use of a structure apart from its implementation
- Binary search for the insertion point
- Dynamic allocation and reading a file with a header

### Technical highlight
Binary search finds the position in O(log n), but the shift still costs O(n) per insertion; in exchange, peeking and removing the maximum is O(1). That trade-off is exactly what Lab 5 improves with a heap, bringing both insert and remove to O(log n).
