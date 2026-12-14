# CES-11 · Lab 4: Bubble, Quick e Merge Sort na Prática | Bubble, Quick and Merge Sort in Practice

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-11, Algoritmos e Estruturas de Dados (ITA)  
> **Linguagem:** C (no estilo da disciplina, compilado como `.cpp`)  
> **Tópicos:** algoritmos de ordenação, recursão, análise assintótica, medição experimental  
> **Entregáveis:** código e relatório experimental (`Lab4_..._relatório.pdf`)

### Sentido do lab
Implementar três algoritmos de ordenação e **confirmar com experimento** o que a teoria diz sobre eles: O(n²) para o Bubble Sort e O(n log n) para o Quick Sort e o Merge Sort. Mostra conhecimento geral de algoritmos de ordenação e de análise de complexidade, na teoria e na prática.

### A missão
Ordenar vetores de strings de até 50 caracteres com os três métodos, contando as comparações e medindo o tempo de cada um, e gravar uma saída por método. Depois, rodar séries de testes com entradas cada vez maiores e escrever um relatório que compara os números medidos com as ordens de complexidade esperadas.

### O que o código faz
- Uma função `Compara` envolve o `strcmp` e incrementa um contador global, o que permite contar comparações sem mexer nos algoritmos.
- **Bubble Sort**: a versão clássica, com n − 1 passadas.
- **Quick Sort**: partição de Lomuto, com o último elemento como pivô, e recursão nas duas partes.
- **Merge Sort**: recursivo, com o vetor auxiliar de intercalação alocado **uma única vez**, como global.
- Os três ordenam cópias do mesmo vetor original, e o tempo é medido com `clock()` só durante a ordenação.

### Resultados do relatório

| Algoritmo | Maior entrada ordenada em até 2 s |
|---|---|
| Bubble Sort | 11.000 strings |
| Quick Sort | 2.100.000 strings |
| Merge Sort (vetor auxiliar local) | 1.900.000 strings |
| Merge Sort (vetor auxiliar global) | 2.200.000 strings |

- O Bubble Sort fez exatamente n(n − 1)/2 comparações em todos os testes, a cerca de 34 ns por comparação.
- No Merge Sort, a razão comparações / (n log n) ficou praticamente constante (variação abaixo de 5%).
- No Quick Sort, o tempo seguiu n log n, e o relatório investiga por que o número de comparações cresceu um pouco acima disso, mostrando que ainda está longe do pior caso quadrático.

### O que o lab treina
- Três estratégias de ordenação: trocas sucessivas, partição e intercalação
- Instrumentar código para medir (contador de comparações, cronômetro)
- Método experimental: séries de testes, tabelas, gráficos, razões normalizadas
- Efeito de decisões de implementação no desempenho real

### Destaque técnico
Alocar o vetor auxiliar do Merge Sort uma vez só, em vez de a cada intercalação, aumentou em cerca de 16% o tamanho de entrada ordenado no mesmo tempo (de 1,9 para 2,2 milhões). E a diferença entre O(n²) e O(n log n) aparece em escala: no mesmo limite de 2 segundos, o Merge Sort ordenou cerca de 200 vezes mais strings que o Bubble Sort.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-11, Algorithms and Data Structures (ITA, Brazil)  
> **Language:** C (course style, compiled as `.cpp`)  
> **Topics:** sorting algorithms, recursion, asymptotic analysis, experimental measurement  
> **Deliverables:** code and an experimental report (`Lab4_..._relatório.pdf`, in Portuguese)

### Purpose of the lab
Implementing three sorting algorithms and **confirming experimentally** what theory says about them: O(n²) for Bubble Sort and O(n log n) for Quick Sort and Merge Sort. It shows general knowledge of sorting algorithms and complexity analysis, in theory and in practice.

### The mission
Sort arrays of strings of up to 50 characters with the three methods, counting comparisons and timing each one, and write one output per method. Then run test series with ever larger inputs and write a report comparing the measured numbers with the expected complexity classes.

### What the code does
- A `Compara` function wraps `strcmp` and increments a global counter, so comparisons are counted without touching the algorithms.
- **Bubble Sort**: the classic version, with n − 1 passes.
- **Quick Sort**: Lomuto partition, with the last element as pivot, recursing on both sides.
- **Merge Sort**: recursive, with the merge buffer allocated **only once**, as a global.
- All three sort copies of the same original array, and time is measured with `clock()` around the sort only.

### Results from the report

| Algorithm | Largest input sorted within 2 s |
|---|---|
| Bubble Sort | 11,000 strings |
| Quick Sort | 2,100,000 strings |
| Merge Sort (local buffer) | 1,900,000 strings |
| Merge Sort (global buffer) | 2,200,000 strings |

- Bubble Sort made exactly n(n − 1)/2 comparisons in every test, at about 34 ns per comparison.
- For Merge Sort, the ratio comparisons / (n log n) stayed nearly constant (under 5% variation).
- For Quick Sort, time tracked n log n, and the report investigates why the comparison count grew slightly above that, showing it is still far from the quadratic worst case.

### What the lab trains
- Three sorting strategies: successive swaps, partitioning and merging
- Instrumenting code for measurement (comparison counter, timer)
- Experimental method: test series, tables, charts, normalized ratios
- How implementation choices affect real performance

### Technical highlight
Allocating Merge Sort's buffer once, instead of on every merge, raised the input size sorted in the same time by about 16% (from 1.9 to 2.2 million). And the gap between O(n²) and O(n log n) shows at scale: within the same 2-second limit, Merge Sort sorted about 200 times more strings than Bubble Sort.
