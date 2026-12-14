# CES-10 · Lab 2: Relatório de Missão | Mission Report

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-10, Introdução à Computação (ITA)  
> **Linguagem:** C  
> **Tópicos:** tipos primitivos e seus limites, aritmética inteira, laços, formatação de saída

### Sentido do lab
Primeiro contato sério com a linguagem: ler dados, fazer contas e escrever um relatório com formato exato. O ponto central é perceber que, em C, todo tipo tem um tamanho em bytes e um limite, e que escolher o tipo errado faz o número estourar. Mostra domínio dos fundamentos de C: tipos de dados, seus limites e entrada e saída formatada.

### A missão
Para N missões de voo, ler o raio do radar, o tempo de voo em segundos e o número de pontos de rota, e gerar um relatório por missão com:
- o volume da esfera do radar, com 3 casas decimais;
- o tempo de voo convertido em horas, minutos e segundos;
- o número de combinações de rota (o fatorial do número de pontos);
- a classificação da rota (padrão até 30.000 combinações, complexa acima disso);
- quantos bytes a variável de rotas precisaria (`short`, `int` ou `long long`).

### O que o código faz
Um laço processa cada missão. A conversão de tempo usa divisão inteira e resto (`/` e `%`). O fatorial é calculado com um acumulador em `unsigned long long`. O valor final é comparado com `__UINT16_MAX__` e `__UINT32_MAX__` para decidir o menor tipo que o comportaria, e `sizeof` informa o tamanho em bytes.

### O que o lab treina
- Tipos inteiros e de ponto flutuante, com e sem sinal
- Divisão inteira contra divisão real
- `scanf` e `printf` com os especificadores certos para cada tipo
- Constantes com `#define`
- Laços acumuladores

### Destaque técnico
O fatorial cresce muito rápido: 20! já passa de 2,4 × 10¹⁸, perto do teto de um inteiro de 64 bits sem sinal (cerca de 1,8 × 10¹⁹). Por isso o cálculo é feito em `unsigned long long`, e o programa ainda informa qual seria o menor tipo suficiente para cada resultado.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-10, Introduction to Computing (ITA, Brazil)  
> **Language:** C  
> **Topics:** primitive types and their limits, integer arithmetic, loops, output formatting

### Purpose of the lab
The first real contact with the language: read data, compute, and write a report in an exact format. The key idea is that every C type has a size in bytes and a limit, and picking the wrong one makes the number overflow. It shows command of C fundamentals: data types, their limits and formatted input and output.

### The mission
For N flight missions, read the radar radius, the flight time in seconds and the number of route waypoints, and print a report per mission with:
- the volume of the radar sphere, with 3 decimal places;
- the flight time converted to hours, minutes and seconds;
- the number of route combinations (the factorial of the number of waypoints);
- the route class (standard up to 30,000 combinations, complex above that);
- how many bytes the route variable would need (`short`, `int` or `long long`).

### What the code does
A loop handles each mission. The time conversion uses integer division and remainder (`/` and `%`). The factorial is computed with an accumulator in `unsigned long long`. The result is compared with `__UINT16_MAX__` and `__UINT32_MAX__` to find the smallest type that would hold it, and `sizeof` reports its size in bytes.

### What the lab trains
- Integer and floating-point types, signed and unsigned
- Integer division versus real division
- `scanf` and `printf` with the right format specifier for each type
- Constants with `#define`
- Accumulator loops

### Technical highlight
Factorials grow very fast: 20! is already above 2.4 × 10¹⁸, close to the ceiling of an unsigned 64-bit integer (about 1.8 × 10¹⁹). That is why the computation runs in `unsigned long long`, and the program also reports the smallest type that would fit each result.
