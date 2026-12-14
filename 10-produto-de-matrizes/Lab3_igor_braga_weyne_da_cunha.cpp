// Igor Braga Weyne da Cunha
// Turma 30.1
// Exercício 3: Produto de Matrizes
//
// Programa compilado com VsCode
// Setembro de 2026
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int contador = 0; // Variável para armazenar a quantidade de chamadas da função calculaRecursivamente
int guardak[21][21]; // Matriz para guardar os k's que são os minimos de cada chamada calculaRecursivamente(i,j)

// struct para guardar as matrizes da entrada 
typedef struct {
    int L; // linhas
    int C; // colunas
} matrizes;

// --------------------------------------------------
// calculaRecursivamente
// Calcula, usando recursão, qual é o total de multiplicações escalares mínimos.
// além disso, também guarda os k's em que ocorrem esses mínimos para
// depois serem utilizados na impressão do melhor caminho para realizar o produto. 
// --------------------------------------------------
long long int calculaRecursivamente(int i, int j, matrizes *p) {

    contador ++; // Conta essa chamada

    long long int q = 0; 
    long long int minimo = -1; // Começa com -1 para marcar que não foi "medido" ainda

    if (i==j) return 0; 
    {
        for (int k = i; k < j; k++) 
        {
            q =  calculaRecursivamente(i, k, p) + calculaRecursivamente(k+1, j, p) + (long long) p[i].L * p[k].C * p[j].C;
            if (minimo > q || minimo == -1) // Para quando achar um novo k q gera mínimo 
            {
                guardak[i][j] = k; // Guarda o k que minimiza a chamada (i,j)
                minimo = q; // Atualiza o mínimo
            }
        } 
        
        return minimo ; // Resultado final de chamadas recursivas que será impresso 
    }
}

// --------------------------------------------------
// imprimeCabecalho}
// Imprime o cabeçalho no arquivo de saida
// --------------------------------------------------
void imprimeCabecalho (FILE *arquivoSaida) {

    fprintf(arquivoSaida, "Em meu caminho, Havia uma pedra \n");
    fprintf(arquivoSaida, "Havia uma pedra \n");
    fprintf(arquivoSaida, "Em meu caminho \n\n");

    return; 
}


// --------------------------------------------------
// imprimeFormatado
// Imprime no arquivo de saída o intervalo a- b que for dado 
// separando se for na esquerda (tem que pular caracteres se não for um intervalo)
// ou na direita, que não precisa pular caracteres
// --------------------------------------------------
void imprimeFormatado(FILE *arquivoSaida, int a, int b, bool esquerda) {

    if (a == b) 
    {
        if (esquerda) fprintf(arquivoSaida, "   %2d", a);   
        else fprintf(arquivoSaida, "%2d", a);     
    } 
    else 
    {
        fprintf(arquivoSaida, "%2d-%2d", a, b);            
    }
}

// --------------------------------------------------
// imprime
// Imprime, usando recursão, a melhor ordem para realizar o produto
// --------------------------------------------------
void imprime (FILE *arquivoSaida, int i, int j) {

    if (i==j) return;

    int k = guardak[i][j];

    imprime(arquivoSaida, i,k);
    imprime(arquivoSaida, k+1,j);

    // imprime 
    imprimeFormatado(arquivoSaida, i, k, true); // Imprime a esquerda
    fprintf(arquivoSaida, " x "); // Separa esquerda da direita
    imprimeFormatado(arquivoSaida, k + 1, j, false); // Imprime a direita
    fprintf(arquivoSaida, "\n");

    return;
}

int main (void) {
    
    FILE *arquivo = fopen("entrada3.txt", "r");
    if (arquivo == NULL) 
    {
        printf("Erro: arquivo entrada3.txt nao encontrado.\n");
        return EXIT_FAILURE;
    }

    FILE *arquivoSaida = fopen("Lab3_igor_braga_weyne_da_cunha.txt", "w");
    if (arquivoSaida == NULL) 
    {
        printf("Erro: nao foi possivel criar o arquivo de saida.\n");
        fclose(arquivo);
        return EXIT_FAILURE;
    }

    char linha[72]; // Buffer para pular cada linha lida do arquivo
    // Pula 5 linhas
    for (int i = 0; i < 5; i++) 
    {
        fgets(linha, sizeof(linha), arquivo);
    }

    int max = 0; // Variável para ler a quantidade de matrizes que estão no arquivo de entrada
    fscanf(arquivo, "%d", &max);

    // Pula 3 linhas (contando a que tem o max depois de lido)
    for (int i = 0; i < 3; i++) 
    {
        fgets(linha, sizeof(linha), arquivo);
    }
    
    // Aloca memória para guardar a quantidade de matrizes da entrada
    matrizes *p = (matrizes *)malloc(sizeof(matrizes) * (max+1));

    // Lê cada matriz linha e coluna armazenando no vetor de struct p 
    for (int i = 1; i <= max; i++) 
    {
        fscanf(arquivo, "%d %d", &p[i].L, &p[i].C);
    }

    // Guarda o resultado de calculaRecursivamente
    long long int resultado = calculaRecursivamente(1, max, p);

    // Chamada de funcao para imprimir cabeçalho
    imprimeCabecalho(arquivoSaida); 

    // Imprimindo no arquivo de saida: 
    fprintf(arquivoSaida, "Total de multiplicacoes escalares = %lld\n\n", resultado); 
    fprintf(arquivoSaida, "Chamadas da funcao: %d\n\n", contador);
    fprintf(arquivoSaida, "Melhor ordem para realizar o produto:\n");
    imprime(arquivoSaida, 1, max); // Chamada de funcao que imprime formatado a melhor ordem  


    fclose(arquivo);
    fclose(arquivoSaida);
    printf("\n");
    free(p);
    return 0;
}

