#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Função para imprimir a matriz, usada para imprimir a matriz resultante depois da decodificação
void printaMatriz(char **mat, int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%c", mat[i][j]);
        }
        printf("\n");
    }
}

// Função para trocar as linhas guardaks e guardals da matriz, usada para aplicar as operações do tipo R.
void trocaLinhas(char **mat, int guardaks, int guardals) {
    char *trocaLinha = mat[guardaks];
    mat[guardaks] = mat[guardals];
    mat[guardals] = trocaLinha;
}

// Função para trocar as colunas guardaks e guardals da matriz, usada para aplicar as operações do tipo C.
void trocaColunas(char **mat, int guardaks, int guardals, int m) {
    for (int j = 0; j < m; j++) {
        char trocaColuna = mat[j][guardaks];
        mat[j][guardaks] = mat[j][guardals];
        mat[j][guardals] = trocaColuna;
    }
}

int main(void) {

    // Declarando a variável para armazenar cada linha lida no input.
    // Escolhi 130 porque o enunciado diz que cada linha tem no maximo 128 caracteres, 
    // entao 130 garante que haja espaço para o caractere de nova linha e o caractere nulo de fim de string.  
    char leitor[130]; 
    int n = -1;
    int m = 0;
    int max = 1;
    char **mat = malloc(max * sizeof(char *));

    // Lendo cada linha do input ate o final.
    while(fgets(leitor, 130, stdin) != NULL) {

        // Obtendo o tamanho da linha lida.
        int tamanho = strlen(leitor);  

        // Verificando se a linha termina com um caractere de nova linha e corrigindo isso,
        // removendo os caracteres de nova linha do final da string.
        while (tamanho > 0 && (leitor[tamanho-1] == '\n' || leitor[tamanho-1] == '\r')) {
            leitor[--tamanho] = '\0';
        }

        // Se a linha estiver vazia, interrompe o loop.
        if (tamanho == 0) {
            break;  
        }

        // n representa o numero de caracteres da primeira linha lida, e eh usado para verificar se 
        // as linhas subsequentes tem o mesmo numero de caracteres.
        if (n == -1){
            n = tamanho; 
        }

        // Se o tamanho da linha atual for diferente de n, significa que as linhas nao tem o mesmo numero de caracteres,
        // e o programa exibe uma mensagem de erro e termina com um codigo de falha.
        else if (tamanho != n) {
            printf("mensagem corrompida");
            return EXIT_FAILURE;
        }    

        if (m == max) {
            max++ ;
            mat = realloc(mat, max * sizeof(char *));
        }

        // Aloca exatamente n chars e copia do leitor.
        mat[m] = malloc(n * sizeof(char));
        for (int j = 0; j < n; j++){
            mat[m][j] = leitor[j];
        }
        m++;
    }
    // Verifica se a matriz tem espaco em branco.
    for (int i = 0; i < m; i++)
    for (int j = 0; j < n; j++)
        if (mat[i][j] == ' ') {
            printf("mensagem corrompida");
            return EXIT_FAILURE;
        }
    
    // Cria as variáveis para guardar as operações, usando a mesma ideia 
    // usada para guardar a matriz, mas agora para guardar as operações, seus tipos e os valores de k e l.
    int numOperacoes = 0;
    int maxOperacoes = 1;
    char *guardatipos = malloc(maxOperacoes * sizeof(char));
    int *guardaks = malloc(maxOperacoes * sizeof(int));
    int *guardals = malloc(maxOperacoes * sizeof(int));

    char troca;
    while (scanf(" %c", &troca) == 1) {

        // Valida o tipo.
        if (troca != 'C' && troca != 'R') {
            printf("mensagem corrompida");
            return EXIT_FAILURE;
        }

        // Le k e l, validando se são realmente numeros inteiros.
        int k, l;
        if (scanf("%d", &k) != 1 || scanf("%d", &l) != 1) {
            printf("mensagem corrompida");
            return EXIT_FAILURE;
        }
        // Valida se os valores de k e l estão dentro dos limites da matriz, dependendo do tipo de operação (R ou C).
        if (troca == 'R' && (k < 0 || k >= m || l < 0 || l >= m)) {
            printf("mensagem corrompida");
            return EXIT_FAILURE;
        }
        if (troca == 'C' && (k < 0 || k >= n || l < 0 || l >= n)) {
            printf("mensagem corrompida");
            return EXIT_FAILURE;
        }
        
        // Se o numero de operacoes atingir o limite maximo, aumenta o limite e realoca as variaveis para guardar as operacoes
        // assim garantindo que sempre haja espaço para guardar as operações, sem perder as operações já guardadas,
        // usando a mesma ideia de realocação usada para guardar a matriz.
        if (numOperacoes == maxOperacoes) {
        maxOperacoes++;
        guardatipos = realloc(guardatipos, maxOperacoes * sizeof(char));
        guardaks = realloc(guardaks, maxOperacoes * sizeof(int));
        guardals = realloc(guardals, maxOperacoes * sizeof(int));
        }
        // Guarda as operações em suas respectivas variáveis, na ordem que foram lidas, 
        // para que possam ser aplicadas depois na ordem inversa, 
        // usando o mesmo indice para guardar o tipo da operação e os valores de k e l.
        guardatipos[numOperacoes] = troca;
        guardaks[numOperacoes] = k;
        guardals[numOperacoes] = l;
        numOperacoes++;
    }    
    
    // Aplica as operações de forma inversa(para decodificar) — for decrescente.
    for (int i = numOperacoes - 1; i >= 0; i--) {

        // Se for uma operação do tipo R, troca as linhas k e l da matriz.
        if (guardatipos[i] == 'R') {
            trocaLinhas(mat, guardaks[i], guardals[i]);
        }

        // Se for uma operação do tipo C, troca as colunas k e l da matriz,
        // percorrendo cada linha e trocando os elementos das colunas k e l.
        if (guardatipos[i] == 'C') {
            trocaColunas(mat, guardaks[i], guardals[i], m);
        }
    } 

    // Imprime a matriz resultante depois da decodificação. 
    printaMatriz(mat, m, n);

    // Libera o espaço alocado para a matriz e para as variáveis que guardam as operações, usando free, para evitar vazamento de memória.
    for (int i = 0; i < m; i++) free(mat[i]);
    free(mat);
    free(guardatipos);
    free(guardaks);
    free(guardals);
    return EXIT_SUCCESS ; 

}