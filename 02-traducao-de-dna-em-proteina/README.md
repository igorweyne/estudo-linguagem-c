# CES-10 · Lab 3: Do DNA à Proteína | From DNA to Protein

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-10, Introdução à Computação (ITA)  
> **Linguagem:** C  
> **Tópicos:** strings, vetores multidimensionais, tabela de consulta, validação de entrada, busca de padrão

### Sentido do lab
Trabalhar com strings em C, onde texto é só um vetor de `char` terminado em `'\0'` e cada byte precisa ser planejado. O problema vem da biologia: traduzir DNA em proteína, como faz a célula. Mostra conhecimento geral de manipulação de strings em C.

### A missão
Ler uma sequência de DNA (até 100 bases) e uma sequência proteica curta, e:
1. validar o DNA: se houver qualquer letra fora de A, C, G e T, imprimir `NOT DNA`;
2. traduzir o DNA códon a códon (3 bases por vez) em aminoácidos, parando no primeiro códon de parada;
3. se nenhum aminoácido for gerado, imprimir `NO PROTEIN`;
4. imprimir a proteína e quantas vezes a sequência proteica aparece dentro dela.

### O que o código faz
O código genético inteiro (64 códons) fica numa tabela `char tabela[64][2][4]`, que liga cada códon à letra do aminoácido. O DNA é percorrido de 3 em 3; cada códon é montado como string e procurado na tabela com `strcmp`. O códon de parada encerra a tradução na hora. Para contar ocorrências, um ponteiro desliza pela proteína (`proteina + i`) e `strncmp` compara a janela com a sequência procurada.

### O que o lab treina
- Strings em C: terminador `'\0'` e dimensionamento de buffers
- Vetores de três dimensões e inicialização de tabelas
- Funções da `string.h` (`strlen`, `strcmp`, `strncmp`)
- Aritmética de ponteiros
- Validação de entrada e saída antecipada do programa

### Destaque técnico
A contagem considera ocorrências sobrepostas: a janela avança uma posição por vez, então `AA` aparece duas vezes em `AAA`. O custo é O(n · m), com n o tamanho da proteína e m o da sequência procurada.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-10, Introduction to Computing (ITA, Brazil)  
> **Language:** C  
> **Topics:** strings, multidimensional arrays, lookup table, input validation, pattern search

### Purpose of the lab
Working with strings in C, where text is just a `char` array ending in `'\0'` and every byte has to be planned. The problem comes from biology: translating DNA into protein, the way a cell does. It shows general knowledge of string handling in C.

### The mission
Read a DNA sequence (up to 100 bases) and a short protein sequence, then:
1. validate the DNA: if any letter is not A, C, G or T, print `NOT DNA`;
2. translate the DNA codon by codon (3 bases at a time) into amino acids, stopping at the first stop codon;
3. if no amino acid is produced, print `NO PROTEIN`;
4. print the protein and how many times the protein sequence appears in it.

### What the code does
The whole genetic code (64 codons) lives in a `char tabela[64][2][4]` table that maps each codon to its amino acid letter. The DNA is walked 3 bases at a time; each codon is built as a string and looked up with `strcmp`. A stop codon ends the translation immediately. To count occurrences, a pointer slides along the protein (`proteina + i`) and `strncmp` compares each window with the target sequence.

### What the lab trains
- C strings: the `'\0'` terminator and buffer sizing
- Three-dimensional arrays and table initialization
- `string.h` functions (`strlen`, `strcmp`, `strncmp`)
- Pointer arithmetic
- Input validation and early exit

### Technical highlight
The count includes overlapping matches: the window moves one position at a time, so `AA` appears twice in `AAA`. The cost is O(n · m), where n is the protein length and m the length of the target sequence.
