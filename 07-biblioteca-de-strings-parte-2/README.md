# CES-10 · Lab 7, Parte 2: Biblioteca Modular e Problemas Clássicos de Strings | Modular Library and Classic String Problems

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-10, Introdução à Computação (ITA)  
> **Linguagem:** C  
> **Tópicos:** compilação separada, arquivos de cabeçalho, argumentos de linha de comando, janela deslizante

### Sentido do lab
Transformar as funções da Parte 1 numa biblioteca de verdade, separada em interface (`.h`) e implementação (`.c`), e usá-la para resolver problemas clássicos de strings. Mostra conhecimento geral de modularização em C e de algoritmos clássicos de strings.

### A missão
1. Criar `ces10_string.h` e `ces10_string.c`, com as funções da Parte 1 mais `strcpy`, `strcat`, `strdup`, `strlen` e `strcmp`, todas escritas à mão.
2. Escrever um `main.c` que recebe o nome do arquivo de entrada pela linha de comando, lê um número de comando e executa:

| Comando | Tarefa |
|---|---|
| 0 | Comprimento da string |
| 1 | Igualdade entre duas strings |
| 2 | Concatenação |
| 3 | Letras em ordem Z-A e em maiúsculas (só aceita minúsculas) |
| 4 | Teste de palíndromo |
| 5 | Teste de permutação (anagrama) |
| 6 | Maior substring sem caracteres repetidos |

### O que o código faz
- O cabeçalho tem *include guard* e os protótipos; o `.c` tem as implementações; o `main.c` só usa a interface.
- `strdup` aloca a cópia com `malloc` e verifica a falha de alocação.
- O palíndromo é testado invertendo uma cópia e comparando; a permutação, ordenando as duas strings e comparando.
- O comando 6 usa **janela deslizante** com um vetor que guarda a última posição de cada um dos 94 caracteres ASCII imprimíveis.

### O que o lab treina
- Modularização: `.h`, `.c`, *include guard*, protótipos
- `argc` e `argv`
- `switch` como despachante de comandos
- Algoritmos clássicos de string
- Alocação dinâmica dentro de uma biblioteca

### Destaque técnico
A maior substring sem repetição é resolvida em **O(n)**, numa única passada: quando um caractere repetido aparece dentro da janela, o início pula para logo depois da ocorrência anterior, em vez de recomeçar. A solução ingênua testaria todas as substrings, em O(n²) ou pior.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-10, Introduction to Computing (ITA, Brazil)  
> **Language:** C  
> **Topics:** separate compilation, header files, command-line arguments, sliding window

### Purpose of the lab
Turning the Part 1 functions into a real library, split into an interface (`.h`) and an implementation (`.c`), and using it to solve classic string problems. It shows general knowledge of modular C code and of classic string algorithms.

### The mission
1. Build `ces10_string.h` and `ces10_string.c`, with the Part 1 functions plus `strcpy`, `strcat`, `strdup`, `strlen` and `strcmp`, all handwritten.
2. Write a `main.c` that takes the input file name from the command line, reads a command number and runs:

| Command | Task |
|---|---|
| 0 | String length |
| 1 | Equality of two strings |
| 2 | Concatenation |
| 3 | Letters in Z-A order and uppercase (lowercase input only) |
| 4 | Palindrome test |
| 5 | Permutation (anagram) test |
| 6 | Longest substring without repeating characters |

### What the code does
- The header has an include guard and the prototypes; the `.c` file has the implementations; `main.c` only uses the interface.
- `strdup` allocates the copy with `malloc` and checks for allocation failure.
- Palindromes are tested by reversing a copy and comparing; permutations, by sorting both strings and comparing.
- Command 6 uses a **sliding window** with an array that stores the last position of each of the 94 printable ASCII characters.

### What the lab trains
- Modular code: `.h`, `.c`, include guards, prototypes
- `argc` and `argv`
- `switch` as a command dispatcher
- Classic string algorithms
- Dynamic allocation inside a library

### Technical highlight
The longest substring without repeats is solved in **O(n)**, in a single pass: when a repeated character shows up inside the window, the window start jumps right past its previous occurrence instead of starting over. The naive solution would test every substring, in O(n²) or worse.
