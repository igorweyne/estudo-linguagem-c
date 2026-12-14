// Igor Braga Weyne da Cunha
// Turma 30.1
// Exercício 1: Agenda + Vetor simples
//
// Programa compilado com VsCode
// Agosto de 2026
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// enum para representar os comandos possíveis
typedef enum {
    NOVA,
    PROXIMA,
    FIM,
    INVALIDO
} comando;

// struct para armazenar cada tarefa com prioridade e descrição
typedef struct {
    int prioridade; // prioridade da tarefa (1 a 99)
    char descricao[41]; // descrição da tarefa (até 40 caracteres + '\0')
} tarefas;

// struct para representar a fila de tarefas
typedef struct {
    tarefas *tarefa; // Vetor alocado dinamicamente; posicao 0 NAO e usada
    int quantidade;  // Quantos elementos estao ocupados (indices 1..quantidade)
    int capacidade;  // Tamanho maximo
} fila;

//--------------------------------------------------
// StringParaEnum
// Função para converter a string lida na entrada no respectivo valor do enum comando
//--------------------------------------------------
comando StringParaEnum(const char *string){
    if (strcmp(string, "NOVA") == 0) return NOVA;
    if (strcmp(string, "PROXIMA") == 0) return PROXIMA;
    if (strcmp(string, "FIM") == 0) return FIM;
    return INVALIDO;
}

//--------------------------------------------------
// Inicializar
// Função para inicializar a fila de tarefas alocando espaço para capacidade + 1 (posição 0 não é usada)
//--------------------------------------------------
void Inicializar(fila *f, int capacidade) {
    f->capacidade = capacidade;
    f->quantidade = 0;
    f->tarefa = (tarefas *)malloc((capacidade + 1) * sizeof(tarefas));
    if (f->tarefa == NULL) { // Verifica se a alocação de memória falhou
        exit(EXIT_FAILURE); 
    }
}

//--------------------------------------------------
// Finalizar
// Função para liberar a memória alocada para a fila de tarefas
//--------------------------------------------------
void Finalizar(fila *f) {
    free(f->tarefa);
}

//--------------------------------------------------
// FilaVazia
// Função que retorna bool indicando se a fila de tarefas está vazia
//--------------------------------------------------
bool FilaVazia(fila *f) {
    return (f->quantidade == 0); // Se a quantidade de tarefas for 0, a fila está vazia
}

//--------------------------------------------------
// FilaCheia
// Função que retorna bool indicando se a fila de tarefas está cheia
//--------------------------------------------------
bool FilaCheia(fila *f) {
    return (f->quantidade == f->capacidade); // Se a quantidade de tarefas for igual à capacidade, a fila está cheia
}

//--------------------------------------------------
// Inserir
// Função para inserir uma tarefa na fila de acordo com a prioridade, mantendo a ordem crescente
//--------------------------------------------------
void Inserir(fila *f, tarefas *t) {

    // Busca binaria da posicao de insercao: o vetor ocupa os indices 1..quantidade
    int esquerda = 1;
    int direita = f->quantidade;
    int meio;

    while (esquerda <= direita) {
        meio = (esquerda + direita) / 2;
        if (f->tarefa[meio].prioridade <= t->prioridade) {
            esquerda = meio + 1;
        } else {
            direita = meio - 1;
        }
    }

    // Desloca os elementos de esquerda ate f->quantidade uma posicao para a direita
    for (int i = f->quantidade; i >= esquerda; i--) {
        f->tarefa[i + 1] = f->tarefa[i];
    }

    f->tarefa[esquerda] = *t;
    f->quantidade++;
}

//--------------------------------------------------
// ConsultarMax
// Função para consultar e retornar a tarefa de maior prioridade (ultima posicao ocupada do vetor)
//--------------------------------------------------
tarefas ConsultarMax(fila *f) {
    return f->tarefa[f->quantidade];
}

//--------------------------------------------------
// RemoverMax
// Função para remover a tarefa de maior prioridade: basta reduzir a quantidade
//--------------------------------------------------
void RemoverMax(fila *f) {
    f->quantidade--;
}

//--------------------------------------------------
// main
//--------------------------------------------------
int main(void) {
    // Abre o arquivo de entrada e testa se foi aberto com sucesso
    FILE *arquivoOpen = fopen("entrada1.txt", "r");
    if (!arquivoOpen) {
        printf("Erro: arquivo entrada1.txt nao encontrado.\n");
        return EXIT_FAILURE;
    }

    // Cria o arquivo de saída e testa se foi criado com sucesso
    FILE *arquivoSaida = fopen("Lab1_igor_braga_weyne_da_cunha.txt", "w");
    if (!arquivoSaida) {
        printf("Erro: nao foi possivel criar o arquivo de saida.\n");
        fclose(arquivoOpen);
        return EXIT_FAILURE;
    }

    // Escreve o cabeçalho no arquivo de saída
    fprintf(arquivoSaida, "No meu caminho\n");
    fprintf(arquivoSaida, "havia uma pedra.\n");
    fprintf(arquivoSaida, "Igor Weyne - Turma 30.1\n");
    fprintf(arquivoSaida, "Agosto de 2026\n\n");
    fprintf(arquivoSaida, "--------------------------------------------------\n");
    fprintf(arquivoSaida, "RESPOSTAS DAS CONSULTAS\n");
    fprintf(arquivoSaida, "--------------------------------------------------\n");

    char linha[72]; // buffer de uma linha inteira do arquivo (para pular linhas na leitura)

    // Pula as 5 primeiras linhas do cabecalho
    for (int i = 0; i < 5; i++) {
        fgets(linha, sizeof(linha), arquivoOpen);
    }

    // Le a a capacidade da agenda do arquivo de entrada
    int capacidade = 0;
    fscanf(arquivoOpen, "%d ", &capacidade);

    fila filaTarefas; // Cria a fila de tarefas
    Inicializar(&filaTarefas, capacidade); // Inicializa a fila de tarefas

    // Pula as 3 linhas restantes do cabecalho
    for (int i = 0; i < 3; i++) {
        fgets(linha, sizeof(linha), arquivoOpen);
    }

    char cmd[10] = ""; // Variável para armazenar o comando lido do arquivo
    comando enumCmd = INVALIDO; // Variável para armazenar o comando convertido para enum

    // Loop principal para processar os comandos do arquivo
    while (enumCmd != FIM) {
        fscanf(arquivoOpen, "%9s", cmd); // Lê o comando do arquivo
        enumCmd = StringParaEnum(cmd); // Converte a string do comando para o enum correspondente

        switch (enumCmd) {
            case NOVA: {
                tarefas t; // variavel local: a main nao toca no vetor do TAD

                fscanf(arquivoOpen, "%d", &t.prioridade); // Lê a prioridade da tarefa do arquivo
                fscanf(arquivoOpen, " %[^\n]", t.descricao); // Lê a descrição da tarefa do arquivo, incluindo espaços até o final da linha

                // Verifica se a fila de tarefas está cheia
                if (FilaCheia(&filaTarefas)) {
                    fprintf(arquivoSaida, "ERRO     Agenda cheia. Impossivel inserir tarefa: '%s'\n", t.descricao);
                } else {
                    Inserir(&filaTarefas, &t); // Insere a tarefa lida na fila de tarefas
                }
                break;
            }

            case PROXIMA: {
                // Verifica se a fila de tarefas está vazia
                if (FilaVazia(&filaTarefas)) {
                    fprintf(arquivoSaida, "AVISO    Nao ha tarefas na agenda\n");
                } else {
                    tarefas t = ConsultarMax(&filaTarefas); // t assume a tarefa de maior prioridade
                    // Escreve a tarefa de maior prioridade no arquivo de saída
                    fprintf(arquivoSaida, "%2d       %s\n", t.prioridade, t.descricao);
                    RemoverMax(&filaTarefas); // Remove a tarefa de maior prioridade da fila
                }
                break;
            }

            case FIM: {
                // Escreve a mensagem no arquivo de saída
                fprintf(arquivoSaida, "--------------------------------------------------\n");
                fprintf(arquivoSaida, "FICA PARA O DIA SEGUINTE\n");
                fprintf(arquivoSaida, "--------------------------------------------------\n");
                break;
            }

            default: {
                // Comando inválido: escreve a mensagem no arquivo de saída
                fprintf(arquivoSaida, "Comando invalido: %s\n", cmd);
                break;
            }
        }
    }

    // No fim do dia:
    // Desfaz a lista de tarefas, imprimindo as tarefas restantes no arquivo de saída por ondem de prioridade
    if (FilaVazia(&filaTarefas)) {
        fprintf(arquivoSaida, "Agenda vazia! Nao restam tarefas para o dia seguinte.\n");
    } else {
        while (!FilaVazia(&filaTarefas)) {
            tarefas t = ConsultarMax(&filaTarefas);
            fprintf(arquivoSaida, "%2d       %s\n", t.prioridade, t.descricao);
            RemoverMax(&filaTarefas);
        }
    }

    // Finaliza a fila de tarefas e fecha os arquivos
    Finalizar(&filaTarefas);
    fclose(arquivoOpen);
    fclose(arquivoSaida);
    return EXIT_SUCCESS;
}
