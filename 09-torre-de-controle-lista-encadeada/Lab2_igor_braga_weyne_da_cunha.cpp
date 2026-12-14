// Igor Braga Weyne da Cunha
// Turma 30.1
// Exercício 2: Torre de Controle
//
// Programa compilado com VsCode
// Setembro de 2026
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef enum { // enum para os comandos possíveis (para switch case)
    pede_pouso,
    pista_liberada,
    URGENCIA,
    FIM,
    INVALIDO
} comando;

typedef struct voo noh; // criacao do noh para a lista encadeada de voos

struct voo{
    int numero; // Número do voo
    char destino[31]; // Destino do voo (até 30 caracteres + '\0')
    bool urgencia; // Indica se o voo é de urgência
    noh *prox; // Ponteiro para o próximo voo na lista
};

// --------------------------------------------------
// escreveCabecalho
// Função para escrever o cabeçalho no arquivo de saída
// --------------------------------------------------
void escreveCabecalho(FILE *arquivoSaida) {
    fprintf(arquivoSaida, "No meu caminho\n");
    fprintf(arquivoSaida, "havia uma pedra.\n");
    fprintf(arquivoSaida, "AUTORIZACOES DE POUSO\n");
    fprintf(arquivoSaida, "=========================================\n");
    fprintf(arquivoSaida, "FLIGHT  FROM\n\n");
}

// --------------------------------------------------
// StringParaEnum
// Função para converter a string lida na entrada no respectivo valor do enum comando
// --------------------------------------------------
comando StringParaEnum(const char *string) {
    if (strcmp(string, "pede_pouso") == 0) return pede_pouso;
    if (strcmp(string, "pista_liberada") == 0) return pista_liberada;
    if (strcmp(string, "URGENCIA") == 0) return URGENCIA;
    if (strcmp(string, "FIM") == 0) return FIM;
    return INVALIDO;
}

// --------------------------------------------------
// main 
// --------------------------------------------------
int main(void) {
    noh *inicio = NULL; // Ponteiro para o início da lista de voos

    // Abre o arquivo de entrada e testa se foi aberto com sucesso
    FILE *arquivoOpen = fopen("entrada2.txt", "r");
    if (arquivoOpen == NULL) {
        printf("Erro: arquivo entrada2.txt nao encontrado.\n");
        return EXIT_FAILURE;
    }
 
    // Cria o arquivo de saída e testa se foi criado com sucesso
    FILE *arquivoSaida = fopen("Lab2_igor_braga_weyne_da_cunha.txt", "w");
    if (arquivoSaida == NULL) {
        printf("Erro: nao foi possivel criar o arquivo de saida.\n");
        fclose(arquivoOpen);
        return EXIT_FAILURE;
    }
    
    char linha[72]; // Buffer para pular cada linha lida do arquivo

    // Pula as 8 primeiras linhas do cabeçalho
    for(int i = 0; i < 8; i++) {
        fgets(linha, sizeof(linha), arquivoOpen); // Pula as 8 primeiras linhas do cabeçalho
    }

    escreveCabecalho(arquivoSaida); // Escreve o cabeçalho no arquivo de saída
    char cmd[20] = ""; // Variável para armazenar o comando lido do arquivo
    comando enumCmd = INVALIDO; // Variável para armazenar o comando convertido para enum

    // Loop principal para processar cada comando do arquivo de entrada
    while (enumCmd != FIM) { 
        fscanf(arquivoOpen, "%19s", cmd); // Lê o comando do arquivo
        enumCmd = StringParaEnum(cmd); // Converte o comando lido para o respectivo valor do enum comando
        switch(enumCmd)
        {
            case pede_pouso:

                // Lista vazia, insere o voo como primeiro elemento
                if (inicio == NULL) {
                    inicio = (noh *)malloc(sizeof(noh)); // Aloca memória

                    fscanf(arquivoOpen, "%d", &inicio->numero); // Armazena o número
                    fscanf(arquivoOpen, " %[^\n]", inicio->destino); // Armazena o destino 

                    inicio->prox = NULL; // Termina a lista
                    inicio->urgencia = false; // Inicializa com urgência como false
                }

                // Caso contrário, insere o voo no final da lista
                else {
                    noh *novo = (noh *)malloc(sizeof(noh)); // Aloca memória para o novo voo

                    fscanf(arquivoOpen, "%d", &novo->numero); // Armazena o número do voo
                    fscanf(arquivoOpen, " %[^\n]", novo->destino); // Armazena o destino do voo

                    novo->prox = NULL; // Inicializa o próximo ponteiro como NULL (vai para o final da lista)
                    novo->urgencia = false; // Inicializa com urgência como false

                    noh *fim = inicio; // Ponteiro para percorrer a lista até o final
                    while (fim->prox != NULL) { // Enquanto não chegar ao final da lista, continua percorrendo
                        fim = fim->prox;
                    }
                    fim->prox = novo; // Adiciona o novo voo ao final da lista
                }
                break;

            case pista_liberada:
                
                // Caso a lista esteja vazia, escreve no arquivo de saída que nenhum avião está pousando
                if (inicio == NULL) {
                    fprintf(arquivoSaida, "0000    Nenhum aviao pousando\n");
                }
                
                // Caso contrário, registra e remove o primeiro voo da lista, que é o próximo a pousar
                else {
                    // Registra o voo que está pousando no arquivo de saída
                    fprintf(arquivoSaida, "%04d    %s\n", inicio->numero, inicio->destino);

                    // Remove o voo do início da lista
                    noh *removedor = inicio; // Ponteiro para o voo que será removido
                    inicio = inicio->prox; // Atualiza o ponteiro de início da lista para o próximo voo
                    free(removedor); // Libera a memória do voo removido
                }
                fgets(linha, sizeof(linha), arquivoOpen); // Pula o resto da linha do comando pista_liberada
                break;

            case URGENCIA:
                int numeroUrgencia; // Variável para armazenar o número do voo que pediu urgência
                bool achou; // Variável para indicar se o voo de urgência foi encontrado na lista
                
                fscanf(arquivoOpen, "%d", &numeroUrgencia); // Lê o número do voo que pediu urgência

                noh *p; // Ponteiro para percorrer a lista de voos
                noh *anterior; // Ponteiro para armazenar o voo anterior ao voo de urgência

                // Caso a lista esteja vazia, sai do caso pois não há voos para pedir urgência
                if (inicio == NULL) {
                    break;
                }

                // Caso o voo de urgência seja o primeiro da lista, apenas marca como urgente (já está na posição correta)
                if (inicio->numero == numeroUrgencia) {
                    inicio->urgencia = true;
                    break;
                }

                // Caso contrário, procura o voo de urgência na lista
                else {
                    achou = false; // Inicializa a variável achou como false
                    anterior = inicio; // Inicializa o ponteiro anterior como o início da lista
                    p = inicio->prox; // Inicializa o ponteiro p como o próximo voo da lista (já testamos o primeiro voo)

                    // Percorre a lista procurando o numeroUrgencia (até encontrar ou chegar ao final da lista)
                    while (p != NULL && !achou) {
                        if (p->numero == numeroUrgencia) {
                            achou = true; // Marca que o voo de urgência foi encontrado
                        }
                        else { // Vai para o próximo voo se não encontrou o voo de urgência ainda
                            anterior = p;
                            p = p->prox;
                        }
                    }

                    // Caso o voo de urgência tenha sido encontrado (e não ja estiver marcado como urgente), 
                    // reposiciona o voo na lista para a posição correta (antes do primeiro voo não urgente)
                    if (achou && !p->urgencia) {
                        noh *p2 = inicio; // Ponteiro para percorrer a lista de voos e encontrar o primeiro voo não urgente
                        noh *anterior2 = NULL; // Ponteiro para armazenar o voo anterior ao primeiro voo não urgente

                        // Se a lista não tiver nenhum voo urgente, apenas reposiciona o voo de urgência no início da lista
                        if (p2->urgencia == false) { 
                            anterior->prox = p->prox; // Remove o voo de urgência da posição atual
                            p->prox = inicio; // Coloca o voo de urgência no início da lista
                            inicio = p; // Atualiza o ponteiro de início da lista  
                        }

                        // Caso contrário, percorre a lista até encontrar o primeiro voo não urgente e reposiciona o voo de urgência antes dele
                        else {
                            // Percorre a lista até encontrar o primeiro voo não urgente
                            while (p2 != NULL && p2->urgencia == true) {
                                anterior2 = p2;
                                p2 = p2->prox;
                            }

                            // Se o primeiro voo não urgente encontrado não for o mesmo que o voo de urgência, reposiciona o voo de urgência antes dele
                            if (p2 != p) {
                                anterior->prox = p->prox; // Remove o voo de urgência da posição atual
                                p->prox = p2; // Coloca o voo de urgência antes do primeiro voo não urgente encontrado (p2)
                                anterior2->prox = p; // Atualiza o ponteiro ultimo voo urgente (anterior2) para apontar para o novo voo de urgência (p)
                            }
                        }
                        p->urgencia = true; // Por fim, marca o voo como urgente
                    }

                    // Caso o voo de urgência não tenha sido encontrado na lista, imprime uma mensagem de erro no console
                    else printf("Erro: Voo de urgencia nao encontrado na lista.\n");
                }
                fgets(linha, sizeof(linha), arquivoOpen); // Pula o resto da linha do comando URGENCIA (depois de ler o número)
                break;

            case FIM:
                // Começa a escrever a situação da fila no arquivo de saída
                fprintf(arquivoSaida, "\nSituacao da fila\n\n");

                // Caso a lista esteja vazia, escreve no arquivo de saída que a fila está vazia
                if (inicio == NULL) {
                    fprintf(arquivoSaida, "A fila está vazia, sem aviões sobrevoando o aeroporto!!\n");
                }

                // Caso contrário, escreve no arquivo de saída a situação da fila, registrando cada voo e liberando a memória alocada para cada nó da lista
                else { 
                    // Loop para percorrer a lista de voos e registrar cada voo no arquivo de saída
                    while (inicio != NULL) {

                    // Registra o voo no arquivo de saída
                    fprintf(arquivoSaida, "%04d    %s\n", inicio->numero, inicio->destino); 

                    // Remove o voo da lista e libera a memória alocada para ele
                    noh *removedor = inicio;
                    inicio = inicio->prox;
                    free(removedor);
                    }
                }
                break;

            case INVALIDO: // Apenas um failsafe para caso o comando lido seja inválido
                printf("Comando invalido: %s\n", cmd);
                return EXIT_FAILURE;
        }
    }

    // Fecha os arquivos de entrada e saída
    fclose(arquivoOpen); 
    fclose(arquivoSaida); 
    return EXIT_SUCCESS;
}