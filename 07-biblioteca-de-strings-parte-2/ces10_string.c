// Arquivo: ces10_string.c
//
// [CES -10] T30: Lab07.II
// Igor Braga Weyne da Cunha
// 9430

#include "ces10_string.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

void sort(char *str, Order order) {
    int tamanho = 0; // Usado para calcular internamente tamanho da string sem usar string.h
    while(str[tamanho] != '\0'){
        tamanho++; // Percorre a string até o fim somando 1 ao tamanho em cada iteração
    }
    char temporario; // Usado para trocar ordem de 2 caracteres no bubble sort
    // Garante que a ordenação estará correta fazendo ela se repetir tamanho - 1 vezes 
    // A cada iteração, pelo menos 1 caractere estara correto (o ultimo)
    for(int i = 0; i < tamanho - 1 ; i++){
        // Percorre a string testando as duplas de caracteres seguidas
        for(int j = 0; j < tamanho - i - 1; j++) { 
            // Testa se a ordem esta errada para o ASCENDING
            if (order == ASCENDING && str[j] > str[j+1]){  
                // Troca os caracteres
                temporario = str[j];
                str[j] = str[j+1];
                str[j+1] = temporario;
            }
            // Testa se a ordem esta errada para o DESCENDING
            if (order == DESCENDING && str[j] < str[j+1]){
                // Troca os caracteres
                temporario = str[j];
                str[j] = str[j+1];
                str[j+1] = temporario;
            }
        }
    }
    return ; // return void
}

// Funcao que recebe a string e um char e testa 1 por 1 todos os termos em ordem
// ate achar o primeiro onde há o char e retorna ele
char* strchr(const char *str, char ch){
    while (*str != '\0'){ // Percorre ate o fim
        if(*str == ch){
            // Retorna o lugar onde o char foi encontrado
            return (char*) str ; // Casting para nao fazer ele agir como um >const< char
        }
        str++; // Anda pra frente na string
    }
    return NULL ; // Se percorreu ate o fim e nao encontrou, retorna nulo
}

// Funcao que acha por binary search a primeira aparicao de um char dentro de uma string 
// e retorna o seu lugar na string
char* bstrchr(const char *str, char ch){
    // Variaveis usadas para delimitar os possiveis lugares onde o char procurado
    // pode estar
    int esquerda = 0, direita = 0; 
    while(str[direita] != '\0'){
        direita++; // Para a direita virar o fim da string
    }
    direita--; 
    
    // Se esquerda > direita e o caractere nao foi encontrado, 
    // todos ja foram testados e ele nao esta presente
    while(esquerda <= direita){ 
    // A cada iteraçao garante que o int meio sera o meio dos possiveis lugares
    // que o char pode estar
    int meio = (esquerda + direita)/2; 

    if(str[meio] == ch){ 
        // Anda para a esquerda enquanto o termo da esquerda for igual ao da direita
        // garantindo que sera a >primeira< aparicao
        // (meio > 0 impede ler str[-1] quando o char esta na posicao 0)
        while(meio > 0 && str[meio-1] == ch){
            meio-- ; 
        }
        return (char*)&str[meio]; // Retorna o lugar do char encontrado
    }
    else if(str[meio] < ch)
        esquerda = meio + 1; // Se for menor, muda a busca para depois do meio
    else 
        direita = meio - 1; // Se for maior, muda a busca para antes do meio
    }
    
    return NULL ; // Se nao for encontrado, retorna nulo
}

// Funcao procura uma substring dentro de uma string e retorna 
// o lugar do primeiro termo dela
char* strstr(const char *str, const char *substr){
    for(int i = 0; str[i] != '\0'; i++) { // Percorre toda a string
        int j = 0;
        // Esse while soma 1 a j, começando do termo str[i], a cada termo igual da 
        // substring aos proximos depois de str[i] 
        while (substr[j] != '\0' && str[i + j] == substr[j]){
            j++; 
        }
        if (substr[j] == '\0'){ // Se foi igual ate o fim de j, a substring inteira estava la
            // retorna o lugar da string que achou a substring
            return (char *)&str[i]; // Casting para nao fazer ele agir como um >const< char
        }
    }
    return NULL; // Se nao achou a substring retorna nulo
}

// Funcao que copia a string src para dest
char * strcpy ( char * dest , const char * src ){
    int i = 0;
    for (i = 0; src[i] != '\0'; i++) { // Percorre a string src
        dest[i] = src[i]; // Copia o caractere de src para dest
    }
    dest[i] = '\0'; // Coloca o \0 no final da string
    return dest; // Retorna a string copiada
}

// Funcao que concatena a string src no final da string dest
char * strcat ( char * dest , const char * src ){
    int i = 0, j = 0;
    // Encontra o final da string dest
    while (dest[i] != '\0') {
        i++;
    }
    // Copia a string src para o final de dest
    while (src[j] != '\0') {
        dest[i + j] = src[j];
        j++;
    }
    dest[i + j] = '\0'; // Coloca o \0 no final da string
    return dest; // Retorna a string concatenada
}

char * strdup ( const char * str ) {
    int tamanho = 0;
    while (str[tamanho] != '\0') { // Calcula o tamanho da string
        tamanho++;
    }
    char *nova_str = (char *)malloc((tamanho + 1) * sizeof(char)); // Aloca memoria para a nova string
    if (nova_str == NULL) { // Verifica se a alocacao foi bem sucedida
        return NULL; // Retorna NULL se a alocacao falhar
    }
    strcpy(nova_str, str);
    return nova_str;
}

size_t strlen ( const char * str ){
    size_t tamanho = 0;
    while (str[tamanho] != '\0') { // Calcula o tamanho da string
        tamanho++;
    }
    return tamanho; // Retorna o tamanho da string
}

int strcmp ( const char * lhs , const char * rhs ){
    int i = 0;
    while (lhs[i] != '\0' && rhs[i] != '\0') { // Percorre as strings enquanto nao chegar ao fim de nenhuma
        if (lhs[i] != rhs[i]) { // Compara os caracteres correspondentes
            return (int) lhs[i] - (int) rhs[i]; // Retorna a diferença entre os caracteres
        }
        i++; // Anda para frente nas strings
    }
    // Aqui pelo menos uma das strings acabou. Se as duas acabaram juntas, a diferenca e 0 (iguais).
    // Se so uma acabou, ela e prefixo da outra: o '\0' (valor 0) e menor que qualquer caractere,
    // entao a diferenca indica a string mais curta como menor (ex.: "abc" < "abcd").
    return (int) lhs[i] - (int) rhs[i];
}