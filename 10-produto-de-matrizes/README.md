# CES-11 · Lab 3: Produto de Cadeia de Matrizes | Matrix Chain Multiplication

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-11, Algoritmos e Estruturas de Dados (ITA)  
> **Linguagem:** C (no estilo da disciplina, compilado como `.cpp`)  
> **Tópicos:** recursão, otimização, subestrutura ótima, reconstrução da solução, análise de custo

### Sentido do lab
Resolver um problema de otimização clássico por recursão e **medir** quanto essa recursão custa. É o problema que costuma introduzir programação dinâmica nos cursos de algoritmos. Mostra conhecimento geral de recursão aplicada a problemas de otimização e da base da programação dinâmica.

### A missão
Dada uma sequência de até 20 matrizes com suas dimensões, descobrir em que ordem multiplicá-las (onde pôr os parênteses) para gastar o **menor número de multiplicações escalares**. A saída traz:
- o total mínimo de multiplicações;
- quantas vezes a função recursiva foi chamada;
- a melhor ordem, passo a passo, como uma lista de produtos parciais.

### O que o código faz
- `calculaRecursivamente(i, j)` testa todos os pontos de corte k entre i e j e fica com o menor custo:
  `custo(i, j) = min { custo(i, k) + custo(k+1, j) + Lᵢ · Cₖ · Cⱼ }`.
- Guarda o k vencedor de cada par (i, j) numa tabela `guardak`.
- `imprime` percorre essa tabela recursivamente, em pós-ordem, e reconstrói a sequência de produtos na ordem em que devem ser feitos.
- Um contador global registra cada chamada; o produto das dimensões é feito em `long long` para não estourar.

### O que o lab treina
- Divisão e conquista e subestrutura ótima
- Guardar decisões para reconstruir a solução, e não só o valor
- Recursão em duas frentes: calcular e imprimir
- Medir empiricamente o custo de um algoritmo

### Destaque técnico
O contador de chamadas deixa visível que a recursão pura recalcula os mesmos subproblemas muitas vezes, e por isso cresce de forma exponencial com o número de matrizes. Guardando o resultado de cada par (i, j) já calculado (memoização), o mesmo algoritmo cai para O(n³). O lab mostra na prática **por que** a programação dinâmica existe.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-11, Algorithms and Data Structures (ITA, Brazil)  
> **Language:** C (course style, compiled as `.cpp`)  
> **Topics:** recursion, optimization, optimal substructure, solution reconstruction, cost analysis

### Purpose of the lab
Solving a classic optimization problem with recursion and **measuring** what that recursion costs. This is the problem algorithms courses usually use to introduce dynamic programming. It shows general knowledge of recursion applied to optimization problems and of the basis of dynamic programming.

### The mission
Given a chain of up to 20 matrices and their dimensions, find the order in which to multiply them (where to place the parentheses) that uses the **fewest scalar multiplications**. The output shows:
- the minimum total of multiplications;
- how many times the recursive function was called;
- the best order, step by step, as a list of partial products.

### What the code does
- `calculaRecursivamente(i, j)` tries every split point k between i and j and keeps the cheapest:
  `cost(i, j) = min { cost(i, k) + cost(k+1, j) + Lᵢ · Cₖ · Cⱼ }`.
- It stores the winning k for each pair (i, j) in a `guardak` table.
- `imprime` walks that table recursively, in post-order, and rebuilds the sequence of products in the order they must be done.
- A global counter records every call; dimension products use `long long` to avoid overflow.

### What the lab trains
- Divide and conquer and optimal substructure
- Storing decisions to rebuild the solution, not just its value
- Recursion on two fronts: computing and printing
- Measuring an algorithm's cost empirically

### Technical highlight
The call counter makes it visible that plain recursion recomputes the same subproblems over and over, so it grows exponentially with the number of matrices. Storing the result of each pair (i, j) once computed (memoization) brings the same algorithm down to O(n³). The lab shows in practice **why** dynamic programming exists.
