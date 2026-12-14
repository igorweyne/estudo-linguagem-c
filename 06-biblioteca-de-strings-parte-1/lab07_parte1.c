// [CES -10] T30: Lab07.I
// Igor Braga Weyne da Cunha
// 9430

#include <stdio.h>
#include <stdlib.h>

// enum para dizer a funcao sort como ordenar
typedef enum {ASCENDING, DESCENDING, INVALID} Order ; 

// Funcao que recebe o endereco da string e a ordem que quer organiza-la 
// e organiza ela por bubble sort
void sort(char *str, Order order) {
    int tamanho = 0; // Usado para calcular internamente tamanho da string sem usar string.h
    char temporario; // Usado para trocar ordem de 2 caracteres no bubble sort
    while(str[tamanho] != '\0'){
        tamanho++; // Percorre a string até o fim somando 1 ao tamanho em cada iteração
    }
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

int main(void) {

    FILE *input = fopen("input.txt", "r"); // Abre o arquivo em modo read
    if (!input){ // Testa se o arquivo foi aberto corretamente
        printf("Erro: o arquivo input.txt não foi encontrado.") ;
        return EXIT_FAILURE ;
    }

    // Le os tamanhos das strings
    int n = 0 , m = 0 ;
    fscanf(input, "%d", &n);
    fscanf(input, "%d", &m);
    // Testa se os dados foram dados conforme indicado no lab
    if (m > n){
        printf("os dados estao incorretos, a substring eh maior que a string");
        fclose(input);
        return EXIT_FAILURE;
    } 

    // Le as strings
    char *str = malloc((n+1) * sizeof(char)) ; // Aloca o tamanho correto pra string + \0
    char *substr = malloc ((m+1) * sizeof(char)); // Aloca o tamanho correto pra substring + \0
    fscanf(input, "%s", str);
    fscanf(input, "%s", substr);

    FILE *output = fopen("output.txt", "w") ; // Cria o arquivo em modo write
    if(!output){ // Testa se foi aberto corretamente
        printf("Erro: o arquivo output.txt nao pode ser criado");
        fclose(input);
        return EXIT_FAILURE;
    }
    // Guarda as informaçoes dos lugares do char e da substring 
    // antes de reordenar 
    char* coordChar = strchr(str, substr[0]); 
    char* coordString = strstr(str, substr);

    // Escreve no arquivo a string em ordem crescente
    fprintf(output, "str crescente: ");
    sort(str, ASCENDING); // sort crescente
    for(int i = 0; i < n ; i++){ // Percorre a string printando cada caractere
        fprintf(output, "%c", str[i]); 
    }
    fprintf(output, "\n"); // pula linha

    // Guarda o lugar do char encontrado em binary search na string
    // organizada em ordem crescente
    char* coordBinaryChar = bstrchr(str, substr[0]); 

    // Escreve no arquivo a string em ordem decrescene
    fprintf(output, "str decrescente: ");
    sort(str, DESCENDING); // sort decrescente
    for(int i = 0; i < n ; i++){ // Percorre a string printando cada caractere
        fprintf(output, "%c", str[i]);
    }
    fprintf(output, "\n"); // pula linha

    if (coordChar != NULL){ // se achou caractere
        // escreve no output o lugar do caractere encontrado
        fprintf(output, "char encontrado: pos %d strchr\n", coordChar - str); 
    }
    else{ // se nao achou
        fprintf(output, "char nao encontrado: strchr\n"); 
    }

    if (coordBinaryChar != NULL){ // se achou caractere
        // escreve no output o lugar do caractere encontrado em binary search 
        fprintf(output, "char encontrado: pos %d bstrchr\n", coordBinaryChar - str);
    }
    else{ // se nao achou 
        fprintf(output, "char nao encontrado: bstrchr\n"); 
    }

     if (coordString != NULL){ // se achou a substring
        // escreve no output o lugar da string encontrada
        fprintf(output, "substr encontrada: pos %d\n", coordString - str);
    }
    else{ // se nao achou
        fprintf(output, "substr nao encontrada\n"); 
    }
    
    free(str); free(substr); // Libera strings
    fclose(input) ; fclose(output) ; // Fecha arquivos
    return EXIT_SUCCESS ; // EXIT SUCESS!
}