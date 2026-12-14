# CES-11 · Lab 6: Caminho Crítico (PERT/CPM) | Critical Path (PERT/CPM)

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-11, Algoritmos e Estruturas de Dados (ITA)  
> **Linguagem:** C (no estilo da disciplina, compilado como `.cpp`)  
> **Tópicos:** grafos dirigidos, busca em profundidade (DFS), detecção de ciclos, ordenação topológica, caminho mais longo em DAG

### Sentido do lab
Aplicar teoria de grafos a um problema real de gestão de projetos. O método PERT/CPM responde quanto tempo, no mínimo, um projeto leva e quais tarefas não podem atrasar sem atrasar o projeto inteiro. Mostra conhecimento geral de grafos e de seus algoritmos clássicos (DFS, ordenação topológica).

### A missão
Ler um projeto com até 52 tarefas (identificadas por letras de A a Z e de a a z), cada uma com descrição, duração em semanas e lista de pré-requisitos. Então:
1. verificar se há **ciclo** de dependências; se houver, imprimir o ciclo e parar, porque o projeto é impossível;
2. senão, imprimir uma **ordenação topológica** das tarefas;
3. calcular o **tempo mínimo** do projeto;
4. imprimir o **caminho crítico**, com descrição e duração de cada tarefa.

No caso de teste da disciplina (a construção de uma casa, com 14 tarefas), o resultado é 44 semanas, pelo caminho A, B, C, E, F, J, L, N.

### O que o código faz
- **Leitura:** analisa cada linha de trás para frente, separando pré-requisitos, duração e uma descrição de tamanho variável, e monta a matriz de adjacência (pré-requisito → tarefa).
- **Ciclo:** DFS com três estados (não descoberto, descoberto, terminado). Chegar a um vértice descoberto e ainda não terminado é uma aresta de retorno, ou seja, um ciclo; o vetor de predecessores reconstrói o ciclo para imprimi-lo.
- **Ordem topológica:** cada vértice é empilhado quando termina (pós-ordem); desempilhar dá a ordem topológica.
- **Tempo mínimo:** na ordem topológica, o término mínimo de cada tarefa é a sua duração mais o maior término entre os pré-requisitos (programação dinâmica num grafo acíclico).
- **Caminho crítico:** segue de trás para frente o pré-requisito que deu o maior término e imprime o caminho na ordem certa.

### O que o lab treina
- Representação de grafos por matriz de adjacência
- DFS recursiva com marcação de estados
- Detecção e reconstrução de ciclos
- Ordenação topológica
- Caminho mais longo em grafo acíclico dirigido (DAG)
- Leitura de texto com formato não trivial

### Destaque técnico
Um único DFS resolve duas coisas de uma vez: detecta ciclos e produz a ordem topológica. Com a ordem em mãos, o caminho mais longo, que em grafo geral é um problema difícil, sai numa só passada linear sobre o DAG. Com matriz de adjacência, o custo total é O(V²), mais que suficiente para 52 tarefas.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-11, Algorithms and Data Structures (ITA, Brazil)  
> **Language:** C (course style, compiled as `.cpp`)  
> **Topics:** directed graphs, depth-first search (DFS), cycle detection, topological sort, longest path in a DAG

### Purpose of the lab
Applying graph theory to a real project-management problem. The PERT/CPM method answers how long a project takes at minimum and which tasks cannot slip without delaying the whole project. It shows general knowledge of graphs and their classic algorithms (DFS, topological sort).

### The mission
Read a project with up to 52 tasks (labeled A to Z and a to z), each with a description, a duration in weeks and a list of prerequisites. Then:
1. check for a dependency **cycle**; if there is one, print it and stop, because the project is impossible;
2. otherwise, print a **topological ordering** of the tasks;
3. compute the project's **minimum duration**;
4. print the **critical path**, with each task's description and duration.

On the course's test case (building a house, with 14 tasks), the result is 44 weeks, along the path A, B, C, E, F, J, L, N.

### What the code does
- **Parsing:** reads each line backwards, splitting prerequisites, duration and a variable-length description, and fills the adjacency matrix (prerequisite → task).
- **Cycle:** DFS with three states (undiscovered, discovered, finished). Reaching a vertex that is discovered but not finished is a back edge, that is, a cycle; the predecessor array rebuilds the cycle so it can be printed.
- **Topological order:** each vertex is pushed onto a stack when it finishes (post-order); popping the stack gives the topological order.
- **Minimum duration:** in topological order, each task's earliest finish is its duration plus the largest finish among its prerequisites (dynamic programming on an acyclic graph).
- **Critical path:** walks back through the prerequisite that produced the largest finish and prints the path in the right order.

### What the lab trains
- Graph representation with an adjacency matrix
- Recursive DFS with state marking
- Cycle detection and reconstruction
- Topological sorting
- Longest path in a directed acyclic graph (DAG)
- Parsing text with a non-trivial format

### Technical highlight
A single DFS does two jobs at once: it detects cycles and produces the topological order. With that order, the longest path, which is a hard problem on general graphs, comes out of one linear pass over the DAG. With an adjacency matrix the total cost is O(V²), more than enough for 52 tasks.
