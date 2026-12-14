# CES-10 · Lab 4: Decodificador de Mensagens | Message Decoder

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-10, Introdução à Computação (ITA)  
> **Linguagem:** C  
> **Tópicos:** alocação dinâmica, ponteiro para ponteiro, leitura até EOF, validação, inversão de operações

### Sentido do lab
Sair da memória fixa e passar a gerenciar memória à mão com `malloc`, `realloc` e `free`, quando não se sabe de antemão o tamanho da entrada. Mostra conhecimento geral de alocação dinâmica e gerenciamento de memória em C.

### A missão
Uma mensagem foi escondida numa matriz de caracteres, embaralhada por uma sequência de trocas de linhas (`R k l`) e de colunas (`C k l`). O programa recebe a matriz (número de linhas desconhecido, até 128 caracteres por linha) e a lista de trocas, desfaz o embaralhamento e imprime a mensagem original. Se a entrada estiver inválida (linhas de tamanhos diferentes, espaços, operação desconhecida ou índice fora da matriz), imprime `mensagem corrompida` e encerra com código de erro.

### O que o código faz
- Lê linha por linha com `fgets` até o fim da entrada, removendo `\n` e `\r` (funciona com arquivos de Windows e de Linux).
- Guarda a matriz como `char **`: o vetor de linhas cresce com `realloc` e cada linha é alocada com o tamanho exato.
- Guarda as operações em três vetores dinâmicos paralelos (tipo, k, l).
- Aplica as operações **de trás para frente**, porque desfazer uma sequência é aplicar as inversas na ordem contrária, e cada troca é a sua própria inversa.
- Libera toda a memória alocada antes de sair.

### O que o lab treina
- `malloc`, `realloc` e `free`, sem vazamento de memória
- Ponteiro para ponteiro e matriz alocada linha a linha
- Leitura robusta de entrada e validação de cada dado
- Códigos de saída (`EXIT_SUCCESS`, `EXIT_FAILURE`)
- Divisão do programa em funções pequenas

### Destaque técnico
Trocar duas linhas custa O(1): como cada linha é um ponteiro, basta trocar os ponteiros, sem copiar caracteres. Já trocar duas colunas custa O(m), porque é preciso passar por todas as linhas.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-10, Introduction to Computing (ITA, Brazil)  
> **Language:** C  
> **Topics:** dynamic allocation, pointer to pointer, reading until EOF, validation, undoing operations

### Purpose of the lab
Moving from fixed-size memory to managing memory by hand with `malloc`, `realloc` and `free`, when the input size is not known in advance. It shows general knowledge of dynamic allocation and memory management in C.

### The mission
A message was hidden in a character matrix and scrambled by a sequence of row swaps (`R k l`) and column swaps (`C k l`). The program reads the matrix (unknown number of rows, up to 128 characters each) and the list of swaps, undoes the scrambling and prints the original message. If the input is invalid (rows of different lengths, spaces, unknown operation or out-of-range index), it prints `mensagem corrompida` ("corrupted message") and exits with an error code.

### What the code does
- Reads line by line with `fgets` until end of input, stripping `\n` and `\r` (works with both Windows and Linux files).
- Stores the matrix as `char **`: the row array grows with `realloc` and each row is allocated with its exact size.
- Stores the operations in three parallel dynamic arrays (type, k, l).
- Applies the operations **in reverse order**, because undoing a sequence means applying the inverses backwards, and each swap is its own inverse.
- Frees every allocated block before exiting.

### What the lab trains
- `malloc`, `realloc` and `free`, with no memory leaks
- Pointer to pointer and a matrix allocated row by row
- Robust input reading and validation of every value
- Exit codes (`EXIT_SUCCESS`, `EXIT_FAILURE`)
- Splitting the program into small functions

### Technical highlight
Swapping two rows costs O(1): since each row is a pointer, only the pointers are swapped, with no characters copied. Swapping two columns costs O(m), because every row has to be visited.
