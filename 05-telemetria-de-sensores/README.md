# CES-10 · Lab 6: Telemetria dos Sensores H8 | H8 Sensor Telemetry

**[🇧🇷 Português](#pt)** · **[🇺🇸 English](#en)**

<a id="pt"></a>
## 🇧🇷 Português

> **Disciplina:** CES-10, Introdução à Computação (ITA)  
> **Linguagem:** C  
> **Tópicos:** `struct`, `enum`, `union`, leitura e escrita de arquivos, tratamento de erros

### Sentido do lab
Criar tipos próprios para representar dados do mundo real e trabalhar com arquivos, em vez de teclado e tela. É o lab em que o C deixa de ser só números e strings e passa a modelar registros. Mostra conhecimento geral de tipos compostos em C (`struct`, `enum` e `union`) e de leitura e escrita de arquivos.

### A missão
Ler o arquivo `dados_h8.txt`, com N leituras de sensores H8. Cada leitura traz um código, um tipo e um valor:
- `L` luminosidade (inteiro), `P` pressão e `T` temperatura (reais), cada um com sua faixa válida;
- `S` status em texto (`OPERANDO`, `FALHA` ou `DESLIGADO`);
- qualquer outro tipo deixa o sensor desligado.

O programa classifica cada sensor como operando, em falha (valor fora da faixa) ou desligado, e grava em `relatorio.txt` os códigos dos sensores ativos e as médias de temperatura, pressão e luminosidade, truncadas no número de casas pedido.

### O que o código faz
- Define `struct Dado` com código, tipo, um `enum` de estado e uma `union` anônima que guarda **um** valor: luminosidade, pressão ou temperatura.
- Usa `switch` sobre o tipo para ler o valor certo, validar a faixa e acumular soma e contagem.
- Converte o status em texto para o `enum` com uma função própria.
- Trunca as médias (não arredonda) com conversão para `int`, e evita divisão por zero quando não há leituras válidas.
- Verifica a abertura de cada arquivo e fecha os dois em todos os caminhos de saída.

### O que o lab treina
- `struct`, `enum` e `union`
- `fopen`, `fscanf`, `fgetc`, `fprintf` e `fclose`
- Tratamento de erro de entrada e saída
- Vetor de structs
- Diferença entre truncar e arredondar

### Destaque técnico
A `union` funciona como uma *tagged union*: o campo `tipo` diz qual membro está em uso, e os três valores dividem o mesmo espaço de memória. Cada registro ocupa só o espaço do maior membro, e não a soma dos três.

---

<a id="en"></a>
## 🇺🇸 English

> **Course:** CES-10, Introduction to Computing (ITA, Brazil)  
> **Language:** C  
> **Topics:** `struct`, `enum`, `union`, file input and output, error handling

### Purpose of the lab
Creating custom types to represent real-world data, and working with files instead of keyboard and screen. This is the lab where C stops being only numbers and strings and starts modeling records. It shows general knowledge of C compound types (`struct`, `enum` and `union`) and of file input and output.

### The mission
Read the file `dados_h8.txt`, with N readings from H8 sensors. Each reading has a code, a type and a value:
- `L` luminosity (integer), `P` pressure and `T` temperature (floats), each with its own valid range;
- `S` a text status (`OPERANDO`, `FALHA` or `DESLIGADO`: operating, failure, off);
- any other type marks the sensor as off.

The program classifies each sensor as operating, failed (value out of range) or off, and writes to `relatorio.txt` the codes of the active sensors and the average temperature, pressure and luminosity, truncated to the required number of decimals.

### What the code does
- Defines `struct Dado` with a code, a type, a state `enum` and an anonymous `union` holding **one** value: luminosity, pressure or temperature.
- Uses a `switch` on the type to read the right value, check its range and accumulate sum and count.
- Converts the text status into the `enum` with a helper function.
- Truncates the averages (no rounding) through an `int` cast, and avoids division by zero when there are no valid readings.
- Checks that each file opened and closes both on every exit path.

### What the lab trains
- `struct`, `enum` and `union`
- `fopen`, `fscanf`, `fgetc`, `fprintf` and `fclose`
- I/O error handling
- Arrays of structs
- Truncating versus rounding

### Technical highlight
The `union` works as a *tagged union*: the `tipo` field says which member is in use, and the three values share the same memory. Each record takes only the space of its largest member, not the sum of all three.
