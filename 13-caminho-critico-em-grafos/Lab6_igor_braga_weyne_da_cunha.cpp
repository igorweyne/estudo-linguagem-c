// [CES-11] Lab 6: Caminho Critico
// Igor Braga Weyne da Cunha

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ==================================================
// DEFINICOES GLOBAIS
// ==================================================

// Variaveis do grafo 
int  M[53][53];                     // matriz de adjacencias
bool existe[53];                    // bool que determina se a tarefa apareceu na entrada
int  duracao[53];                   // duracao lida da entrada
char descricao[53][31];             // descricao lida da entrada
int  nTarefas;                      // quantidade de tarefas lidas

// Variaveis auxiliares do teste de ciclo e da ordem topologica 
enum Marca {INICIO, DESCOBERTO, TERMINADO};
Marca estado[53];                    // marcacao de cada no na DFS
int  pred[53];                      // predecessor de cada no na DFS (para imprimir o ciclo)
int  pilha[53];                     // pilha com a pos ordem
int  topo;                          // topo da pilha
bool ciclo;                         // determina se DFS encontrou um ciclo
int  cicloIni, cicloFim;            // a aresta cicloFim -> cicloIni fecha o ciclo
int  ordemTopo[53];                 // ordem topologica (inversa da pilha)

// Variaveis auxiliares do caminho critico 
int  TMT[53];                       // Tempo Minimo de Termino de cada tarefa
int  maior[53];                     // maior TMT entre os predecessores diretos de cada tarefa
int  ant[53];                       // predecessor dono do maior[x]
int  tempoMinimo;                   // tempo minimo do projeto (maior TMT)
int  fimCritico;                    // tarefa com o maior TMT (fim do caminho critico)

// ==================================================
// FUNCOES AUXILIARES
// ==================================================

// Transforma a letra no indice: A = 1 ... z = 52
int Indice(char c)
{
    if (c >= 'A' && c <= 'Z') return c - 'A' + 1;
    if (c >= 'a' && c <= 'z') return c - 'a' + 27;
    return 0;
}

// Inverso de Indice
char Letra(int i)
{
    if (i <= 26) return 'A' + i - 1;
    return 'a' + i - 27;
}

// ==================================================
// LEITURA DA ENTRADA
// ==================================================

void LerEntrada(FILE *entrada)
{
    // definição de variáveis
    char linha[201];                        // uma linha da entrada
    char c;
    int  t, fim, p, ini, k;

    for (k = 0; k < 7; k++)                 // pula as 7 linhas de cabecalho
        fgets(linha, 201, entrada);

    nTarefas = 0;
    while (fscanf(entrada, " %c", &c) == 1 && Indice(c) != 0) {   // para na linha de traços
        t = Indice(c);
        fgets(linha, 201, entrada);    // resto da linha

        // tira o '\n' e os espacos do fim
        fim = strlen(linha) - 1;
        if (linha[fim] == '\n') fim--;
        while (linha[fim] == ' ') fim--;

        // Antecessores: do fim ate o espaco antes deles
        p = fim;
        while (linha[p] != ' ') {
            if (linha[p] != ',' && linha[p] != '.')
                M[Indice(linha[p])][t] = 1; // pre-requisito -> tarefa
            p--;
        }
        while (linha[p] == ' ') p--;        // pula os espacos ate a duracao

        // Duração: volta ate o espaco antes dela e monta o numero.
        fim = p;
        while (linha[p] != ' ' && p > 32) p--;
        duracao[t] = 0;
        for (k = p + 1; k <= fim; k++)
            duracao[t] = duracao[t] * 10 + (linha[k] - '0'); // transforma a linha lida em numero inteiro
        while (linha[p] == ' ') p--;        // pula os espacos ate a descricao

        // Descricao: do primeiro caractere depois dos espacos do inicio ate p
        ini = 0;
        while (linha[ini] == ' ') ini++;
        for (k = ini; k <= p; k++)
            descricao[t][k - ini] = linha[k];
        descricao[t][p - ini + 1] = '\0';

        existe[t] = true;
        nTarefas++;
    }
}

// ==================================================
// DFS: TESTE DE CICLO E ORDEM TOPOLOGICA
// ==================================================

// DFS em pos-ordem. Se um sucessor esta descoberto e nao
// terminado, ele esta na pilha: achou o ciclo, marca
void DFS(int n)
{
    int v;
    estado[n] = DESCOBERTO;
    for (v = 1; v < 53; v++)
        if (M[n][v]) {                      // v sucessor de n
            if (estado[v] == DESCOBERTO) {   // descoberto e nao terminado
                ciclo = true;
                cicloIni = v;               // a aresta n -> v fecha o ciclo
                cicloFim = n;
                return;
            }
            if (estado[v] == INICIO) {       // v nao foi descoberto
                pred[v] = n;
                DFS(v);
                if (ciclo) return;
            }
        }
    estado[n] = TERMINADO;
    pilha[++topo] = n;                      // empilha no "retorno" do no
}

// Travessia: inicia todos como nao descobertos e chama a DFS a partir de todo
// no ainda nao descoberto (o ciclo pode estar numa parte nao alcancada antes)
void TravessiaDFS()
{
    int n;
    for (n = 1; n < 53; n++) {
        estado[n] = INICIO;
        pred[n] = 0;
    }
    topo = 0;
    ciclo = false;
    for (n = 1; n < 53 && !ciclo; n++)
        if (existe[n] && estado[n] == INICIO)
            DFS(n);
}

// Ordem topologica = desempilhar tudo (inversa da ordem de retorno)
void OrdemTopologica()
{
    int i = 0;
    while (topo > 0)
        ordemTopo[++i] = pilha[topo--];
}

// Imprime o ciclo na ordem das setas: cicloFim -> cicloIni -> ... -> cicloFim
// Seguindo pred a partir de cicloFim, o ciclo sai de tras para frente; por isso
// ele e guardado num vetor e impresso ao contrario.
void ImprimeCiclo(FILE *saida)
{
    int seq[53], k = 0, i;
    int x = cicloFim;
    seq[k++] = x;
    while (x != cicloIni) {
        x = pred[x];
        seq[k++] = x;
    }
    fprintf(saida, "%c", Letra(cicloFim));
    for (i = k - 1; i >= 0; i--)
        fprintf(saida, " -> %c", Letra(seq[i]));
    fprintf(saida, "\n");
}

// ==================================================
// TEMPO MINIMO E CAMINHO CRITICO
// ==================================================

// Calcula o TMT de cada tarefa percorrendo a ordem topologica:
// TMT[x] = duracao[x] + max{ TMT[y] tq existe y -> x }
void CalculaTempoMinimo()
{
    int i, x, y;
    for (y = 1; y < 53; y++) {
        maior[y] = 0;
        ant[y] = 0;                         // nenhum
    }
    for (i = 1; i <= nTarefas; i++) {
        x = ordemTopo[i];
        TMT[x] = duracao[x] + maior[x];
        for (y = 1; y < 53; y++)
            if (M[x][y] && (ant[y] == 0 || TMT[x] > maior[y])) {   // y sucessor de x
                maior[y] = TMT[x];
                ant[y] = x;
            }
    }
    // tempo minimo do projeto = maior TMT (nao o da "ultima" tarefa).
    tempoMinimo = 0;
    fimCritico = 0;
    for (i = 1; i <= nTarefas; i++) {
        x = ordemTopo[i];
        if (TMT[x] >= tempoMinimo) {
            tempoMinimo = TMT[x];
            fimCritico = x;
        }
    }
}

// Imprime o caminho critico do inicio ao fim (contrario de  fimCritico -> ant[fimCritico] ...) 
void ImprimeCaminhoCritico(FILE *saida)
{
    int seq[53], k = 0, i;
    int x = fimCritico;
    while (x != 0) {
        seq[k++] = x;
        x = ant[x];
    }
    fprintf(saida, "TAREFA        DESCRICAO           DURACAO\n\n");
    for (i = k - 1; i >= 0; i--)
        fprintf(saida, "  %c   %-30s%3d\n", Letra(seq[i]), descricao[seq[i]], duracao[seq[i]]);
}

// ==================================================
// SAIDA
// ==================================================

// Cabecalho: exatamente 5 linhas antes do traco
void ImprimeCabecalho(FILE *saida)
{
    fprintf(saida, "CES-11 - Lab 6: Caminho Critico\n");
    fprintf(saida, "PERT/CPM\n");
    fprintf(saida, "Prof. Armando\n");
    fprintf(saida, "Aluno: Igor Braga Weyne da Cunha\n");
    fprintf(saida, "\n");
}

// Linha de tracos que separa as partes da saida
void ImprimeTraco(FILE *saida)
{
    fprintf(saida, "%s", "------------------------------------------------------------");
}

// ==================================================
// MAIN
// ==================================================

int main()
{
    int i;

    FILE *entrada = fopen("entrada6.txt", "r");
    if (!entrada) {
        printf("Erro: arquivo entrada6.txt nao encontrado.\n");
        return EXIT_FAILURE;
    }
    LerEntrada(entrada);
    fclose(entrada);

    FILE *saida = fopen("Lab6_igor_braga_weyne_da_cunha.txt", "w");
    if (!saida) {
        printf("Erro: nao foi possivel criar o arquivo de saida.\n");
        return EXIT_FAILURE;
    }
    ImprimeCabecalho(saida);
    ImprimeTraco(saida);
    fprintf(saida, "\n\n");

    // Teste de ciclo + encontrar ordem topologica
    TravessiaDFS();
    if (ciclo) {
        fprintf(saida, "ENCONTRADO CICLO:\n\n");
        ImprimeCiclo(saida);
        fprintf(saida, "\nPortanto e´ impossivel buscar caminho critico.\n\n");
        ImprimeTraco(saida);
        fclose(saida);
        return EXIT_SUCCESS;
    }

    // Imprimir a ordem topologica (se não achou ciclo)
    OrdemTopologica();
    fprintf(saida, "UMA ORDENACAO TOPOLOGICA:\n\n");
    for (i = 1; i <= nTarefas; i++)
        fprintf(saida, "%c%s", Letra(ordemTopo[i]), i < nTarefas ? " " : "\n");
    fprintf(saida, "\n");
    ImprimeTraco(saida);
    fprintf(saida, "\n\n");

    // Tempo minimo
    CalculaTempoMinimo();
    fprintf(saida, "TEMPO MINIMO PARA O PROJETO:  %d semanas\n\n", tempoMinimo);
    ImprimeTraco(saida);
    fprintf(saida, "\n\n");

    // Caminho critico
    fprintf(saida, "CAMINHO CRITICO:\n\n");
    ImprimeCaminhoCritico(saida);
    fprintf(saida, "\n");
    ImprimeTraco(saida);

    fclose(saida);
    return EXIT_SUCCESS;
}   