# CES-10 · Lab 5: Índice de Estabilidade | Stability Index

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-10, Introdução à Computação (ITA)  
> **Linguagem:** C  
> **Tópicos:** recursão, casos base, relações de recorrência, validação de entrada

### Sentido do lab
Aprender recursão: uma função que resolve um problema chamando a si mesma para problemas menores, e que só termina porque tem casos base bem definidos. Mostra conhecimento geral de recursão e de como transformar uma recorrência em código.

### A missão
Calcular o índice de estabilidade (IE) de uma janela de tamanho n, definido pela recorrência:

```
IE(n) = IE(n-1) + 2·IE(n-2) + 3·IE(n-3),   com IE(0) = 0, IE(1) = 1, IE(2) = 2
```

Se o IE for no máximo 100.000, o sistema está `Estavel`; acima disso, está `Instavel: ligar propulsores`. Entradas que não sejam um inteiro não negativo geram `Entrada invalida`.

### O que o código faz
A função `calculaIE` traduz a fórmula diretamente: trata os casos base (n ≤ 2) e, para os outros, soma as três chamadas recursivas com seus pesos. O `main` valida a entrada pelo retorno do `scanf` e pelo sinal, calcula o índice em `long long` e imprime o diagnóstico.

### O que o lab treina
- Recursão e pilha de chamadas
- Escolha de casos base que garantem o término
- Passar de uma fórmula matemática para código
- Validação de entrada pelo valor de retorno do `scanf`
- Inteiros de 64 bits para valores que crescem rápido

### Destaque técnico
Cada chamada abre outras três, então o número de chamadas cresce de forma exponencial (no mesmo ritmo da sequência de tribonacci, cerca de 1,84ⁿ). É a recursão "pura", sem guardar resultados já calculados. Esse custo é a porta de entrada para programação dinâmica, que aparece em CES-11 Lab 3.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-10, Introduction to Computing (ITA, Brazil)  
> **Language:** C  
> **Topics:** recursion, base cases, recurrence relations, input validation

### Purpose of the lab
Learning recursion: a function that solves a problem by calling itself on smaller problems, and that only ends because it has well-defined base cases. It shows general knowledge of recursion and of turning a recurrence into code.

### The mission
Compute the stability index (IE) of a window of size n, defined by the recurrence:

```
IE(n) = IE(n-1) + 2·IE(n-2) + 3·IE(n-3),   with IE(0) = 0, IE(1) = 1, IE(2) = 2
```

If IE is at most 100,000 the system is `Estavel` (stable); above that it is `Instavel: ligar propulsores` (unstable: fire thrusters). Input that is not a non-negative integer prints `Entrada invalida` (invalid input).

### What the code does
The `calculaIE` function is a direct translation of the formula: it handles the base cases (n ≤ 2) and, otherwise, adds the three weighted recursive calls. `main` validates the input through `scanf`'s return value and the sign, computes the index as `long long` and prints the verdict.

### What the lab trains
- Recursion and the call stack
- Choosing base cases that guarantee termination
- Turning a math formula into code
- Input validation through `scanf`'s return value
- 64-bit integers for fast-growing values

### Technical highlight
Each call spawns three more, so the number of calls grows exponentially (at the same rate as the tribonacci sequence, about 1.84ⁿ). This is "plain" recursion, with no reuse of results already computed. That cost is the entry point to dynamic programming, which shows up in CES-11 Lab 3.
