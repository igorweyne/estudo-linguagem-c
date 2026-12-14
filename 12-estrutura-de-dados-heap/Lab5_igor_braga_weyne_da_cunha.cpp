// Igor Braga Weyne da Cunha
// Turma 30.1
// Exercício 5: Agenda + Heap
//
// Base do programa (main e interface do TAD) fornecida pelo Prof. Armando.
// Implementação do heap (Inserir e RemoverMax) feita pelo aluno.
//
// Programa compilado com VsCode

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*--------------------------------------------------*/
struct TipoTarefa
{
   char descricao [42];
   int  prioridade;
};
/*--------------------------------------------------*/
// TAD fila de prioridade
struct TipoAgenda
{
   TipoTarefa * vet;  // o vetor
   int quant,         // quantidade de elementos
       MAX;           // quantidade máxima possivel de elementos (será lida do arquivo de entrada)
};
/*--------------------------------------------------*/
void Inicializar (TipoAgenda * Agd, int numero_maximo)
{
   Agd->vet = (TipoTarefa *) malloc ((numero_maximo+1) * sizeof(TipoTarefa));
   Agd->quant = 0;
   Agd->MAX = numero_maximo;
}
/*--------------------------------------------------*/
void Finalizar (TipoAgenda * Agd)
{
   free (Agd->vet);
}
/*--------------------------------------------------*/
bool FilaVazia (TipoAgenda Agd)
{
   return Agd.quant == 0;
}
/*--------------------------------------------------*/
bool FilaCheia (TipoAgenda Agd)
{
   return Agd.quant == Agd.MAX;
}
/*--------------------------------------------------*/
void TrocaPosicao (TipoAgenda * Agd, int pos1, int pos2)
{
   TipoTarefa aux = Agd->vet[pos1];
   Agd->vet[pos1] = Agd->vet[pos2];
   Agd->vet[pos2] = aux;
}
/*--------------------------------------------------*/
void Inserir (TipoAgenda * Agd, TipoTarefa Tar)
{
   if (!FilaCheia(*Agd))
   {
      int posicao = Agd->quant + 1; // nova posicao do elemento a ser inserido
      Agd->vet[posicao] = Tar;
      while (posicao > 1  && Agd->vet[posicao].prioridade > Agd->vet[posicao/2].prioridade)
      {
         TrocaPosicao(Agd, posicao, posicao/2);
         posicao = posicao/2;
      }
      Agd->quant++;
   }
   else
      printf ("ERRO: Agenda cheia. Impossivel inserir.\n");
}
/*--------------------------------------------------*/
void RemoverMax (TipoAgenda * Agd)
{
   if (!FilaVazia(*Agd))
   {
      Agd->vet[1] = Agd->vet[Agd->quant]; // substitui a raiz pelo ultimo elemento da arvore
      Agd->quant--;
      for (int posicao = 1; posicao <= Agd->quant; )
      {
         int fesq = 2*posicao;
         int fdir = 2*posicao + 1;

         if (fesq > Agd->quant) break; // sai do loop

         int fmaior = fesq; // filho esquerda é o maior, por enquanto, veremos se fdir é maior

         if (fdir <= Agd->quant && Agd->vet[fdir].prioridade > Agd->vet[fesq].prioridade) { // se tiver fdir e ele for maior, troca o fmaior
            fmaior = fdir;
         }

         if (Agd->vet[posicao].prioridade < Agd->vet[fmaior].prioridade)
         {
            TrocaPosicao(Agd, posicao, fmaior);
            posicao = fmaior;
         }
         else break; // se o pai for maior que os filhos, sai do loop
      }
      
   }
   else
      printf ("AVISO: Nao ha tarefas na agenda.\n");
}
/*--------------------------------------------------*/
TipoTarefa ConsultarMax (TipoAgenda Agd)
{
   if (!FilaVazia(Agd))
      return Agd.vet[1];
   else
   {
      printf ("AVISO: Nao ha tarefas na agenda.\n");
      return Agd.vet[0]; // Retorna uma tarefa inválida
   }
}
/*--------------------------------------------------*/
int main()
{
   FILE * ent;           // arquivo de entrada
   FILE * sai;           // arquivo de saída
   TipoAgenda A;         // Agenda = fila de prioridade
   TipoTarefa T;         // Cada tarefa na agenda
   int  i;
   int  tamanho_max;     // tamanho maximo da agenda
   char comando [8];     // NOVA, PROXIMA ou FIM
   char linha  [72];     // para pular linhas do cabecalho

   // abrir arquivos
   ent = fopen ("entrada5.txt", "r");
   sai = fopen ("Lab5_igor_braga_weyne_da_cunha.txt", "w");
   // pular 5 linhas iniciais da entrada
   for (i=1; i<=5; i++)
      fgets (linha, 72, ent);
   // ler tamanho maximo e inicializar agenda
   fscanf (ent, "%d", & tamanho_max);
   Inicializar   (&A,   tamanho_max);
   // pular mais 3 linhas da entrada
   for (i=1; i<=3; i++)
      fgets (linha, 72, ent);
   // escrever 5 linhas iniciais na saída
   fprintf(sai, "linha 1: Exemplo de arquivo de saida.             \n");
   fprintf(sai, "linha 2:                                          \n");
   fprintf(sai, "linha 3: Nestas 5 linhas, voce pode escrever      \n");
   fprintf(sai, "linha 4: quaisquer frases, livremente  :-)        \n");
   fprintf(sai, "linha 5:                                          \n");
   fprintf(sai, "--------------------------------------------------\n");
   fprintf(sai, "RESPOSTAS DAS CONSULTAS                           \n");
   fprintf(sai, "--------------------------------------------------\n");
   // Processar cada linha da entrada
   do
   {
      fscanf (ent, " %s ", & comando);
      // comando para Inserir
      if (strcmp (comando, "NOVA")==0)
      {
         fscanf (ent, " %d ", & T.prioridade);
         fgets  (T.descricao, 72, ent);
         if (FilaCheia (A))
              fprintf(sai, "ERRO     Agenda cheia. Impossivel inserir. \n");
         else Inserir (&A, T);
      }
      // comando para Remover
      if (strcmp (comando, "PROXIMA")==0)
        if (FilaVazia (A))
             fprintf(sai, "AVISO    Nao ha tarefas na agenda  :-) \n");
        else
        {
            T = ConsultarMax (A);
            fprintf(sai, "%2d       %s", T.prioridade, T.descricao);
            RemoverMax (&A);
        }
   // até chegar comando "FIM"
   } while (strcmp (comando, "FIM")!=0);
   // Desfazer a fila e imprimir todas as tarefas remanescentes
   fprintf(sai,"\n--------------------------------------------------\n");
   fprintf(sai,  "FICA PARA O DIA SEGUINTE                          \n");
   fprintf(sai,  "--------------------------------------------------\n");
   if (FilaVazia (A))
      fprintf(sai, "Agenda vazia! Nao restam tarefas para o dia seguinte. \n");
   while (! FilaVazia (A))
   {
      T = ConsultarMax (A);
      fprintf(sai, "%2d       %s", T.prioridade, T.descricao);
      RemoverMax (&A);
   }
   // Procedimentos finais
   Finalizar (&A);
   fclose (ent);
   fclose (sai);
   return 0;
}
