# CES-10 · Lab 7, Parte 1: Minha Própria Biblioteca de Strings | My Own String Library, Part 1

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-10, Introdução à Computação (ITA)  
> **Linguagem:** C  
> **Tópicos:** ponteiros, aritmética de ponteiros, ordenação, busca linear e binária, arquivos

### Sentido do lab
Abrir a caixa-preta da `string.h`: reescrever do zero, sem usá-la, funções que a biblioteca padrão já oferece. Para isso é preciso entender de verdade como ponteiros percorrem a memória. Mostra conhecimento geral de ponteiros e de algoritmos básicos de busca e ordenação.

### A missão
Ler de `input.txt` os tamanhos n e m e duas strings (uma string e uma substring), e gravar em `output.txt`:
- a string em ordem crescente e em ordem decrescente;
- a posição do primeiro caractere da substring na string, achada por **busca linear** (`strchr`);
- a mesma posição, agora achada por **busca binária** na string ordenada (`bstrchr`);
- a posição em que a substring aparece na string original (`strstr`).

### O que o código faz
- `sort`: Bubble Sort que recebe um `enum Order` (`ASCENDING` ou `DESCENDING`) e ordena no lugar.
- `strchr`: anda com o ponteiro até achar o caractere ou o `'\0'`.
- `bstrchr`: busca binária que, ao achar o caractere, volta para a esquerda até a **primeira** ocorrência.
- `strstr`: para cada posição, compara caractere a caractere com a substring.
- A posição é obtida pela diferença entre ponteiros (`encontrado - str`). As strings são alocadas com `malloc` no tamanho exato (n + 1).

### O que o lab treina
- Ponteiros, `const` e conversão de ponteiros
- Aritmética de ponteiros para obter índices
- Bubble Sort parametrizado por `enum`
- Busca linear contra busca binária
- Leitura e escrita de arquivos, alocação dinâmica

### Destaque técnico
A busca linear custa O(n) e funciona em qualquer string; a binária custa O(log n), mas só depois de ordenar. O lab coloca as duas lado a lado no mesmo dado, o que mostra na prática quando vale a pena ordenar antes de buscar.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-10, Introduction to Computing (ITA, Brazil)  
> **Language:** C  
> **Topics:** pointers, pointer arithmetic, sorting, linear and binary search, files

### Purpose of the lab
Opening the black box of `string.h`: rewriting from scratch, without using it, functions the standard library already provides. That requires a real understanding of how pointers walk through memory. It shows general knowledge of pointers and of basic searching and sorting algorithms.

### The mission
Read from `input.txt` the lengths n and m and two strings (a string and a substring), and write to `output.txt`:
- the string in ascending and in descending order;
- the position of the substring's first character in the string, found by **linear search** (`strchr`);
- the same position, now found by **binary search** on the sorted string (`bstrchr`);
- the position where the substring appears in the original string (`strstr`).

### What the code does
- `sort`: a Bubble Sort that takes an `enum Order` (`ASCENDING` or `DESCENDING`) and sorts in place.
- `strchr`: moves the pointer until it finds the character or `'\0'`.
- `bstrchr`: a binary search that, once it finds the character, steps left to the **first** occurrence.
- `strstr`: for each position, compares character by character with the substring.
- Positions come from pointer subtraction (`found - str`). Strings are allocated with `malloc` at their exact size (n + 1).

### What the lab trains
- Pointers, `const` and pointer casts
- Pointer arithmetic to get indices
- Bubble Sort parameterized by an `enum`
- Linear versus binary search
- File input and output, dynamic allocation

### Technical highlight
Linear search costs O(n) and works on any string; binary search costs O(log n), but only after sorting. The lab runs both side by side on the same data, which shows in practice when sorting before searching pays off.
