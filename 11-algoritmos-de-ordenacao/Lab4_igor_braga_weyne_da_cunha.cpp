// Igor Braga Weyne da Cunha
// Turma 30.1
// Exercício 4: Ordenação
//
// Programa compilado com VsCode
// Outubro de 2026
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 51  // até 50 caracteres + '\0'

typedef char string[MAX];  // uma string de até 50 caracteres

long long comparacoes;  // contador de comparações do método atual
string *T; // vetor auxiliar global do MergeSort

// --------------------------------------------------
// Compara
// Compara duas strings 
// --------------------------------------------------
int Compara(char *a, char *b) {
    comparacoes++;
    return strcmp(a, b);
}

// --------------------------------------------------
// BubbleSort
// Ordena um vetor de strings usando o método BubbleSort
// --------------------------------------------------
void BubbleSort(string *arr, int n) {
    // Variáveis para ordenação
    int i, j;
    string temp;

    for (i = 0; i < n - 1; i++) { // Percorre o vetor n-1 vezes

        for (j = 0; j < n - i - 1; j++) { // Percorre o vetor até o último elemento não ordenado

            if (Compara(arr[j], arr[j + 1]) > 0) { // Compara arr[j] e arr[j+1], se arr[j] > arr[j+1], troca
                // Troca arr[j] e arr[j+1]
                strcpy(temp, arr[j]);
                strcpy(arr[j], arr[j + 1]);
                strcpy(arr[j + 1], temp);
            }

        }
    }
}

// --------------------------------------------------
// QuickSort
// Ordena um vetor de strings usando o método QuickSort
// --------------------------------------------------
void QuickSort(string *arr, int inicio, int fim) {
    if (inicio >= fim) { // Quebra a recursão quando o vetor tem 0 ou 1 elemento
        return;
    }

    char *pivo = arr[fim]; // Define o pivô como o último elemento do vetor
    string temp; // String para trocar elementos

    int i = (inicio - 1); // i representa o tamanho do vetor menor que o pivô
    for (int j = inicio; j <= fim - 1; j++) {
        if (Compara(arr[j], pivo) <= 0) { // Verifica se o elemento atual é menor ou igual ao pivô

            i++; // Incrementa o tamanho do vetor menor que o pivô
            if (j > i) { // Troca o elemento maior que o pivô pelo menor
                strcpy(temp, arr[i]);
                strcpy(arr[i], arr[j]);
                strcpy(arr[j], temp);
            }

        }
    }

    // Troca o pivô com o primeiro elemento maior que ele
    strcpy(temp, arr[i + 1]); 
    strcpy(arr[i + 1], arr[fim]); 
    strcpy(arr[fim], temp);

    // Chama recursivamente o QuickSort para os dois subvetores (maior e menor q pivô)
    QuickSort(arr, inicio, i);
    QuickSort(arr, i + 2, fim);
}

// --------------------------------------------------
// Merge
// Intercala dois subvetores ordenados em um único vetor ordenado
// --------------------------------------------------
void Merge(string *arr, int inicio, int fim) {
    int meio = (inicio + fim) / 2,
        i = inicio,   // Percorre T
        j = inicio,   // Percorre primeira metade do arr
        k = meio + 1; // Percorre segunda metade do arr

    while (j <= meio && k <= fim) {
        if (Compara(arr[j], arr[k]) <= 0) {
            strcpy(T[i], arr[j]);
            j++;
        } else {
            strcpy(T[i], arr[k]);
            k++;
        }
        i++;
    }

    while (j <= meio) {
        strcpy(T[i], arr[j]);
        j++;
        i++;
    }

    while (k <= fim) {
        strcpy(T[i], arr[k]);
        k++;
        i++;
    }

    for (i = inicio; i <= fim; i++) {
        strcpy(arr[i], T[i]);
    }
}

// --------------------------------------------------
// MergeSort
// Ordena um vetor de strings usando o método MergeSort
// --------------------------------------------------
void MergeSort(string *arr, int inicio, int fim) {
    int meio;

    if (inicio < fim) {
        meio = (inicio + fim) / 2;

        MergeSort(arr, inicio, meio);
        MergeSort(arr, meio + 1, fim);
        Merge(arr, inicio, fim);
    }
}

// --------------------------------------------------
// ImprimeSaida
// Imprime os resultados da ordenação no arquivo de saída
// --------------------------------------------------
void ImprimeSaida(FILE *saida, string *arr, int n, long long comps, float delta_t) {
    fprintf(saida, "Tamanho da entrada: %lld\n", n);
    fprintf(saida, "Comparacoes feitas: %lld\n", comps);
    fprintf(saida, "Tempo de execucao: %.3f segundos\n\n", delta_t);
    fprintf(saida, "--------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        fprintf(saida, "%s\n", arr[i]);
    }
}

// --------------------------------------------------
// main
// --------------------------------------------------
int main(void) {

    // Variáveis para medir o tempo de execução (tiradas do código do professor)
    clock_t inicio,
            fim;
    float   delta_t;

    // Abre o arquivo de entrada 
    FILE *entrada = fopen("entrada4.txt", "r");
    if (entrada == NULL) {
        printf("Erro ao abrir entrada4.txt\n");
        return EXIT_FAILURE;
    }

    // Cria arquivos de saída para cada algoritmo
    FILE *saidaBubble = fopen("Lab4_igor_braga_weyne_da_cunha_bubble.txt", "w");
    FILE *saidaQuick  = fopen("Lab4_igor_braga_weyne_da_cunha_quick.txt", "w");
    FILE *saidaMerge  = fopen("Lab4_igor_braga_weyne_da_cunha_merge.txt", "w");

    // Lê a quantidade de strings
    long long n;
    fscanf(entrada, "%lld", &n);
    fgetc(entrada); // Consome o '\n' após o número

    // Lê as strings originais do arquivo de entrada
    string *original = (string *)malloc(n * sizeof(string));
    for (int i = 0; i < n; i++) {
        fscanf(entrada, "%[^\n]", original[i]);
        fgetc(entrada); // Consome o '\n' após a string
    }

    // Copia o vetor original lido do arquivo para 3 novos vetores, um para cada algoritmo de ordenação
    string *vetBubble = (string *)malloc(n * sizeof(string));
    string *vetQuick  = (string *)malloc(n * sizeof(string));
    string *vetMerge  = (string *)malloc(n * sizeof(string));
    for (int i = 0; i < n; i++) {
        strcpy(vetBubble[i], original[i]);
        strcpy(vetQuick[i], original[i]);
        strcpy(vetMerge[i], original[i]);
    }

    // Aloca T global para o MergeSort
    T = (string *)malloc(n * sizeof(string));

    // Bubble
    comparacoes = 0; // Reseta contagem

    inicio = clock();
    BubbleSort(vetBubble, n); // Tempo contado só na ordenação
    fim = clock();
    delta_t = (fim - inicio) / (float) CLOCKS_PER_SEC;

    // Imprime Bubble
    fprintf(saidaBubble, "Algoritmo: Bubble-Sort\n\n");
    ImprimeSaida(saidaBubble, vetBubble, n, comparacoes, delta_t);

    // Quick
    comparacoes = 0; // Reseta contagem

    inicio = clock();
    QuickSort(vetQuick, 0, n - 1); // Tempo contado só na ordenação
    fim = clock();
    delta_t = (fim - inicio) / (float) CLOCKS_PER_SEC;

    // Imprime Quick
    fprintf(saidaQuick, "Algoritmo: Quick-Sort\n\n");
    ImprimeSaida(saidaQuick, vetQuick, n, comparacoes, delta_t);

    // Merge
    comparacoes = 0; // Reseta contagem

    inicio = clock();
    MergeSort(vetMerge, 0, n - 1); // Tempo contado só na ordenação
    fim = clock();
    delta_t = (fim - inicio) / (float) CLOCKS_PER_SEC;

    // Imprime Merge
    fprintf(saidaMerge, "Algoritmo: Merge-Sort\n\n");
    ImprimeSaida(saidaMerge, vetMerge, n, comparacoes, delta_t);

    // Libera memória e fecha arquivos
    free(original);
    free(vetBubble);
    free(vetQuick);
    free(vetMerge);
    free(T);

    fclose(entrada);
    fclose(saidaBubble);
    fclose(saidaQuick);
    fclose(saidaMerge);

    return EXIT_SUCCESS;
}