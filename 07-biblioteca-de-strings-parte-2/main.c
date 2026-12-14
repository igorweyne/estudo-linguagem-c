// Arquivo: main.c
//
// [CES -10] T30: Lab07.II
// Igor Braga Weyne da Cunha
// 9430

#include "ces10_string.h" 
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) { 
    char *argv1 = argv[1];
    
    FILE *input = fopen(argv1, "r") ; // Abre o arquivo em modo read
    if (!input){ // Testa se o arquivo foi aberto corretamente
        printf("Erro: o arquivo input.txt não foi encontrado.") ;
        return EXIT_FAILURE ;
    }

    int comando; // Variável para armazenar o comando lido do arquivo
    fscanf(input, "%d", &comando); // Lê o comando do arquivo

    char str1[257], str2[257]; // Variáveis para armazenar as strings lidas do arquivo

    switch (comando) { // Verifica o comando lido
        case 0: // Comando 0: Comprimento

            fscanf(input, "%s", str1); // Lê a string

            printf("%zu\n", strlen(str1)); // Imprime o comprimento da string   

            break;
        case 1: // Comando 1: Igualdade

            fscanf(input, "%s", str1); // Le as duas strings
            fscanf(input, "%s", str2);

            if (strlen(str1) != strlen(str2)) { // Verifica se os comprimentos das strings são diferentes 
                printf("diferentes\n");
            } else if (strcmp(str1, str2) == 0) {
                printf("iguais\n");
            } else {
                printf("diferentes\n");
            }
            
            break;
        case 2: // Comando 2: Concatenacao

            fscanf(input, "%s", str1); // Le as duas strings
            fscanf(input, "%s", str2);

            strcat(str1, str2); // Concatena as strings
            printf("%s\n", str1); // Imprime a string resultante

            break;
        case 3: // Comando 3: Z-A Uppercase

            fscanf(input, "%s", str1); // Le a string

            for (int i = 0; str1[i] != '\0'; i++) { 
                if (str1[i] < 'a' || str1[i] > 'z') { // Imprime erro se a string contiver caracteres que não sejam letras minusculas
                    printf("Erro: a string deve conter apenas letras minusculas.\n");
                    return EXIT_FAILURE;
                }
            }
            
            strcpy(str2, str1); // Copia a string para str2
            sort(str2, DESCENDING); // Ordena a string em ordem decrescente
            for (int i = 0; str2[i] != '\0'; i++) { // Converte a string para uppercase
                if (str2[i] >= 'a' && str2[i] <= 'z') {
                    str2[i] = str2[i] - ('a' - 'A');
                } 
            }

            printf("%s\n", str2);

            break;
        case 4: // Comando 4: Palindromo

            if (fscanf(input, "%s", str1) == EOF || strlen(str1) == 0) { // Verifica se a string é vazia lendo    
                printf("palindromo\n");
                return EXIT_SUCCESS;
            }

            strcpy(str2, str1); // Copia a string para str2

            char temp; // Variável temporária para troca de caracteres
            for (int i = 0; i < strlen(str2) / 2; i++) { // Inverte a string str2
                temp = str2[i];
                str2[i] = str2[strlen(str2) - i - 1];
                str2[strlen(str2) - i - 1] = temp;
            }
            
            if (strcmp(str1, str2) == 0) { // Verifica se a string original é igual à string invertida
                printf("palindromo\n");
            } else {
                printf("nao palindromo\n");
            }

            break;
        case 5: // Comando 5: Permutacao

            fscanf(input, "%s", str1); // Le as duas strings
            fscanf(input, "%s", str2);

            sort(str1, ASCENDING); // Ordena as strings em ordem crescente
            sort(str2, ASCENDING);

            if (strcmp(str1, str2) == 0) { // Verifica se as strings ordenadas são iguais
                printf("permutacao\n");
            } else {
                printf("nao permutacao\n");
            }

            break;
        case 6: // Comando 6: Substring maximal

            fscanf(input, "%s", str1);  // Le a string

            int ultima_pos[94]; // Array para armazenar a última posição de cada caractere (ASCII 33 a 126)
            for (int k = 0; k < 94; k++) {
                ultima_pos[k] = -1; // Inicializa o array de última posição com -1
            } 

                int inicio = 0;
                int melhorInicio = 0, maiorTamanho = 0;

                for (int i = 0; i < strlen(str1); i++) { 
                    // Se a última posição onde esse caractere apareceu é maior ou igual ao início da janela atual,
                    // significa que o caractere está repetido dentro da janela — então a janela precisa "encolher"
                    // o novo início passa a ser logo depois da posição onde ele apareceu antes.
                    if (ultima_pos[str1[i] - 33] >= inicio) { 
                        inicio = ultima_pos[str1[i] - 33] + 1; 
                    }

                    ultima_pos[str1[i] - 33] = i; // Atualiza a última posição do caractere atual

                    int tamanho = i - inicio + 1; // Atualiza o tamanho e verifica se é o maior encontrado até agora
                    if (tamanho > maiorTamanho) {
                        maiorTamanho = tamanho;
                        melhorInicio = inicio;
                    }
                }

                for (int k = 0; k < maiorTamanho; k++) { // Imprime a substring máxima sem caracteres repetidos
                    printf("%c", str1[melhorInicio + k]);
                }
            break;
        default: // Comando inválido
            printf("Erro: comando inválido.\n");
    }

    fclose(input); // Fecha o arquivo

    return EXIT_SUCCESS; 
}