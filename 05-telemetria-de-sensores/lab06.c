// [CES -10] T30 : Lab6
// Igor braga Weyne da Cunha
// 9430

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// enum para guardar o estado do dado
typedef enum {OPERANDO, FALHA, DESLIGADO} estadoOperacional ;

// struct que guarda os dados de cada H8
typedef struct { 
    int codigo; // Codigo do dado
    char tipo; // Tipo do dado 
    estadoOperacional estadoOpe ; // enum de estado
    union // Tagged union com os possiveis dados q a entrada pode fornecer
    {
        int luminosidade ;
        float pressao ;
        float temperatura ;
    };

} Dado;

// Funcao para transformar a string lida na entrada no enum estadoOperacional
estadoOperacional string_para_enum(const char *string){
    if (strcmp(string, "OPERANDO") == 0) return OPERANDO;
    if (strcmp(string, "FALHA") == 0) return FALHA;
    if (strcmp(string, "DESLIGADO") == 0) return DESLIGADO;
    else return DESLIGADO; 
}

int main(void)
{
    // Abre o arquivo de entrada na configuracao de leitura 
    FILE *arquivoOpen = fopen("dados_h8.txt", "r");
    if (!arquivoOpen) // Verifica se o arquivo foi encontrado e aberto com sucesso
    {
        printf (" Erro : arquivo  dados_h8.txt nao encontrado.\n") ;
        return EXIT_FAILURE ;
    }

    // Variaveis usadas para calculo das medias dos valores
    float somaL = 0.0, somaP = 0.0, somaT = 0.0 ;
    int qntT = 0, qntP = 0, qntL = 0; 

    float lixo; /* Variavel usada para ler o valor de quando o switch case cai no default
                ou seja, quando o tipo do dado nao eh : T, L, P ou S */

    
    // Cria a variavel, le e guarda nela a quantidade de dados
    int qntDados;
    fscanf(arquivoOpen, "%d", &qntDados);

    Dado dados[qntDados]; // Vetor de struct para guardar todos os dados
    char leitorString[11]; // Variavel auxiliar para ler a string no case 'S' :

    // for para ler todos os dados
    for (int i = 0; i < qntDados ; i++) {

        // Guarda o codigo do dado
        fscanf(arquivoOpen, "%d ", &dados[i].codigo);
        // Guarda o tipo do dado
        dados[i].tipo = fgetc(arquivoOpen);
    
        // Verifica qual o tipo de dado e faz operacoes baseadas nisso
        switch (dados[i].tipo){

            case 'L': 
                fscanf(arquivoOpen, " %d", &dados[i].luminosidade); // Le a luminosidade
                if (dados[i].luminosidade < -42 || dados[i].luminosidade > 255){ // Verifica se eh valido
                    dados[i].estadoOpe = FALHA; // Define status
                }
                else {
                    dados[i].estadoOpe = OPERANDO; // Define status
                    somaL += dados[i].luminosidade ; // Guarda o valor na soma
                    qntL ++; // Aumenta a quantidade
                } 
            break;

            case 'P':
                fscanf(arquivoOpen, " %f", &dados[i].pressao); // Le a pressao

                if (dados[i].pressao < 0.0 || dados[i].pressao > 254.9){ // Verifica se eh valido
                    dados[i].estadoOpe = FALHA; // Define status
                }
                else {
                    dados[i].estadoOpe = OPERANDO; // Define status
                    somaP += dados[i].pressao ; // Guarda o valor na soma
                    qntP ++; // Aumenta a quantidade
                }                 
            break;

            case 'T':
                fscanf(arquivoOpen, " %f", &dados[i].temperatura); // Le a temperatura
                if (dados[i].temperatura < -42.0 || dados[i].temperatura > 199.9){ // Verifica se eh valido
                    dados[i].estadoOpe = FALHA; // Define status
                }
                else {
                    dados[i].estadoOpe = OPERANDO; // Define status
                    somaT += dados[i].temperatura ; // Guarda o valor na soma
                    qntT ++; // Aumenta a quantidade
                }      
            break;

            case 'S':
                fscanf(arquivoOpen, "%s", leitorString); // Le a string
                dados[i].estadoOpe = string_para_enum(leitorString); // Chama a funcao para trocar a string pelo enum
            break;

            default: 
                dados[i].estadoOpe = DESLIGADO; // Define status
                fscanf(arquivoOpen, "%f", &lixo); // Le o valor apenas para pular o proximo valor do input
        }    
    }
    FILE *arquivoDestino = fopen("relatorio.txt", "w") ; // Cria e abre o arquivoDestino pronto para escrita
    if (!arquivoDestino){ // Verifica se o arquivo foi criado e aberto
        printf (" Erro : arquivo relatorio.txt nao pode ser aberto / criado \n");
        fclose (arquivoOpen); // Fecha arquivo
        return EXIT_FAILURE ;
    }

    fprintf(arquivoDestino, "H8 ATIVOS: ") ; // Escreve no arquivoDestino

    int qntOperando = 0; // Variavel para verificar se existem dados validos
    for (int k = 0 ; k < qntDados ; k++){ // Passa por todos os dados verificando o estado

        if (dados[k].estadoOpe == OPERANDO){
            fprintf(arquivoDestino, "%d ", dados[k].codigo) ; // Escreve o codigo dos que estao operando
            qntOperando++; // Aumenta a quantidade
        }
    }
    if (qntOperando == 0 ) fprintf(arquivoDestino, "N/A"); // Caso em que nao ha H8 operando

    if (qntT == 0) { // Evita divisao por 0
        fprintf(arquivoDestino, "\nMEDIA DA TEMPERATURA: 0.0");
    } else { // Escreve a Media truncando 
        fprintf(arquivoDestino, "\nMEDIA DA TEMPERATURA: %.1f", (float) ((int) ((somaT/qntT)*10))/10);
    }

    if (qntP == 0) { // Evita divisao por 0
        fprintf(arquivoDestino, "\nMEDIA DA PRESSAO: 0.000");
    } else { // Escreve a Media truncando 
        fprintf(arquivoDestino, "\nMEDIA DA PRESSAO: %.3f", (float) ((int) ((somaP/qntP)*1000))/1000);
    }

    if (qntL == 0) { // Evita divisao por 0
        fprintf(arquivoDestino, "\nMEDIA DA LUMINOSIDADE: 0.0");
    } else { // Escreve a Media truncando
        fprintf(arquivoDestino, "\nMEDIA DA LUMINOSIDADE: %.1f", (float) ((int) ((somaL/qntL)*10))/10);
    }

    fclose(arquivoOpen); fclose(arquivoDestino); // Fecha arquivos
    return EXIT_SUCCESS ;
}