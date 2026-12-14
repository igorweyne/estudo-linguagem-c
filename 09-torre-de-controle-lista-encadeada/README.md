# CES-11 · Lab 2: Torre de Controle | Control Tower

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-11, Algoritmos e Estruturas de Dados (ITA)  
> **Linguagem:** C (no estilo da disciplina, compilado como `.cpp`)  
> **Tópicos:** lista simplesmente encadeada, fila, manipulação de ponteiros, casos de borda

### Sentido do lab
Sair do vetor e construir uma estrutura ligada por ponteiros, em que cada elemento é alocado separadamente e pode ser movido sem copiar dados. Mostra conhecimento geral de listas encadeadas e de manipulação de ponteiros.

### A missão
Simular a fila de pouso de um aeroporto a partir de comandos lidos de arquivo:
- `pede_pouso`: um voo (número e origem) entra no fim da fila;
- `pista_liberada`: o primeiro voo da fila pousa e sai dela (ou registra que nenhum avião está pousando);
- `URGENCIA`: um voo passa à frente de todos os voos **não urgentes**, mas atrás dos urgentes que já estavam na fila;
- `FIM`: imprimir a situação final da fila.

### O que o código faz
- Cada voo é um nó (`struct voo`) com número, origem, marca de urgência e ponteiro para o próximo.
- Inserção no fim da lista e remoção do início, com `free` em cada nó retirado.
- Na urgência, o código percorre a lista com dois ponteiros (atual e anterior), desliga o nó de onde está e o religa logo antes do primeiro voo não urgente.
- Trata todos os casos de borda: lista vazia, voo já no início, voo já urgente, voo não encontrado, nenhum urgente na fila.
- No `FIM`, imprime e libera os nós restantes.

### O que o lab treina
- Lista encadeada: inserir, remover e mover nós
- Ponteiro anterior para religar a lista
- Fila (FIFO) com duas classes de prioridade
- Gerenciamento de memória por nó

### Destaque técnico
A regra de urgência preserva a ordem de chegada entre os urgentes: o voo urgente entra **depois** do último urgente e **antes** do primeiro não urgente. O resultado são duas filas FIFO numa só lista, sem nenhum vetor auxiliar.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-11, Algorithms and Data Structures (ITA, Brazil)  
> **Language:** C (course style, compiled as `.cpp`)  
> **Topics:** singly linked list, queue, pointer manipulation, edge cases

### Purpose of the lab
Moving from arrays to a pointer-linked structure, where each element is allocated on its own and can be moved without copying data. It shows general knowledge of linked lists and pointer manipulation.

### The mission
Simulate an airport landing queue from commands read from a file:
- `pede_pouso` (landing request): a flight (number and origin) joins the end of the queue;
- `pista_liberada` (runway clear): the first flight lands and leaves the queue (or the log says no plane is landing);
- `URGENCIA` (emergency): a flight moves ahead of every **non-urgent** flight, but behind the urgent ones already queued;
- `FIM` (end): print the final state of the queue.

### What the code does
- Each flight is a node (`struct voo`) with number, origin, an urgency flag and a pointer to the next node.
- Insertion at the tail and removal from the head, with `free` on every removed node.
- On an emergency, the code walks the list with two pointers (current and previous), unlinks the node and relinks it right before the first non-urgent flight.
- It handles every edge case: empty list, flight already first, flight already urgent, flight not found, no urgent flights yet.
- On `FIM`, it prints and frees the remaining nodes.

### What the lab trains
- Linked lists: inserting, removing and moving nodes
- Using a previous pointer to relink the list
- A FIFO queue with two priority classes
- Per-node memory management

### Technical highlight
The emergency rule keeps arrival order among urgent flights: an urgent flight goes **after** the last urgent one and **before** the first non-urgent one. The result is two FIFO queues in a single list, with no auxiliary array.
