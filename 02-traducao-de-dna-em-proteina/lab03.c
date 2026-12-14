#include <stdio.h>
#include <string.h>

int main() {

    // Tabela que relaciona codons com suas respectivas proteinas
    char tabela[64][2][4] = {
        {"GCT","A"}, {"GCC","A"}, {"GCA","A"}, {"GCG","A"},
        {"TGT","C"}, {"TGC","C"},
        {"GAT","D"}, {"GAC","D"},
        {"GAA","E"}, {"GAG","E"},
        {"TTT","F"}, {"TTC","F"},
        {"GGT","G"}, {"GGC","G"}, {"GGA","G"}, {"GGG","G"},
        {"CAT","H"}, {"CAC","H"},
        {"ATT","I"}, {"ATC","I"}, {"ATA","I"},
        {"AAA","K"}, {"AAG","K"},
        {"CTT","L"}, {"CTC","L"}, {"CTA","L"}, {"CTG","L"}, {"TTA","L"}, {"TTG","L"},
        {"ATG","M"},
        {"AAT","N"}, {"AAC","N"},
        {"CCT","P"}, {"CCC","P"}, {"CCA","P"}, {"CCG","P"},
        {"CAA","Q"}, {"CAG","Q"},
        {"CGT","R"}, {"CGC","R"}, {"CGA","R"}, {"CGG","R"}, {"AGA","R"}, {"AGG","R"},
        {"TCT","S"}, {"TCC","S"}, {"TCA","S"}, {"TCG","S"}, {"AGT","S"}, {"AGC","S"},
        {"ACT","T"}, {"ACC","T"}, {"ACA","T"}, {"ACG","T"},
        {"GTT","V"}, {"GTC","V"}, {"GTA","V"}, {"GTG","V"},
        {"TGG","W"},
        {"TAT","Y"}, {"TAC","Y"},
        {"TAA","X"}, {"TAG","X"}, {"TGA","X"}
    };

    // Criando variaveis que serao usadas no problema (lembrando sempre de colocar um a mais pois o ultimo slot sempre ocupado por /0)
    char dna[101];
    char seqProteica[101];
    char proteina[34]; // O tamanho maximo da proteina acontece quando tem o dna maximo e 100/3 = 33 

    // Escaneando as entradas do codigo
    scanf("%s", dna);
    scanf("%s", seqProteica);

    // dnaTamanho tem o valor da quantidade de caracteres da entrada dna
    int dnaTamanho = strlen(dna);

    // Verificação de DNA :
    
    // Esse for passa por cada letra da entrada dna verificando se ela e diferente de ACTG
    for (int i = 0; i < dnaTamanho; i++) {
        if (dna[i] != 'A' &&
            dna[i] != 'T' && 
            dna[i] != 'C' && 
            dna[i] != 'G') //
        { 
            // Caso haja uma letra diferente de ACTG escreve NOT DNA e acaba a compilacao do codigo
            printf("NOT DNA\n"); 
            return 0; 
        }
    }

    // Tradução (escrevendo a proteina) :

    /* Criacao de um contador para passar pelos slots da proteina escrevendo a traducao e de um char que vai assumindo os valores
    de 3 em 3 das letras do input de dna*/
    char codon[4]; 
    int contador = 0;

    // Esse for le (de 3 em 3) o dna e escreve ele na variavel codon a cada iteracao
    for (int i = 0; i + 2 < dnaTamanho; i += 3) {

        codon[0] = dna[i] ;
        codon[1] = dna[i+1] ;
        codon[2] = dna[i+2] ;
        codon[3] = '\0' ;

        // Esse for serve para ler cada uma das opcoes de codon da tabela ate achar a correta
        for(int j = 0; j < 64; j++) {
            
            // Esse if da positivo(0) quando o codon for igual a tabela j
            if(strcmp(codon, tabela[j][0]) == 0) { 

                // Aqui temos o caso em que encontramos um stop codon  usamos o break para parar a leitura nele
                if(tabela[j][1][0] == 'X') {
                    i = dnaTamanho;
                    break;
                }

                // Aqui estamos escrevendo a traducao do codon na variavel da proteina 
                 else {
                    proteina[contador] = tabela[j][1][0];
                    contador++;
                    break;
                }
            }
        }
    }

    // Fechando a proteina (primeira casa depois da traducao sera um \0)
    proteina[contador] = '\0' ;

    /* Verificando se tem proteina (havera proteina se e somente se o contador aumentar, 
    pois no passo anterior o aumento do contador esta no mesmo else que esta sendo escrita a proteina) */

    if (contador == 0){ 
        printf("NO PROTEIN\n0\n");
        return 0;
    }

    // Fazendo a contagem de quantas vezes a sequencia proteica aparece na proteina:

    // O que vai aparcer no output final 
    int quantidade = 0 ; 

    // Criando variaveis para serem usadas no passo final
    int proteinaTamanho = strlen(proteina) ;
    int seqProteicaTamanho = strlen(seqProteica) ;

    /* Para cada iteracao desse for sao comparadas as strlen(seqProteica) primeiras letras da proteina com a seqProteica 
    no caso que sao iguais se soma 1 a quantidade, porem ao fim de cada iteracao retira-se a proxima primeira letra 
    de proteina da comparacao (pois proteina + i muda)*/
    for(int i = 0; i + seqProteicaTamanho - 1 < proteinaTamanho ; i++){

        if (strncmp(proteina + i , seqProteica, seqProteicaTamanho) == 0){ 
            quantidade++ ;
        }
    }

    // A saida final
    printf("%s\n%d\n", proteina, quantidade);
    return 0;
}