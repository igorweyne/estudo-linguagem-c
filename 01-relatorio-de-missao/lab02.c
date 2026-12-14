#include <stdio.h> 
#include <stdint.h>

#define PI 3.14159265

int main(){
 unsigned int contador = 1,contadormissao = 1, missoes, segundo, hora, minuto ; //criando as variaveis q serao usadas 
 float raio, volume ; //criando as variaveis q serao usadas 
 unsigned long long possibilidades ; //criando as variaveis q serao usadas 

 scanf("%i", &missoes) ; //ler a quantidade de missoes

    while(missoes>0){ //fazer as operacoes para cada missao 
        scanf("%f %i %lld", &raio, &segundo, &possibilidades) ; //ler as entradas de cada missao
       
       hora = segundo/3600 ; //por ser um int, o valor quebrado é truncado para um inteiro
       minuto = segundo%3600 / 60 ; //o valor de segundo%3600 é o resto de segundo por 3600, que dividido por 60 é truncado para o minuto
       segundo = (segundo%3600)%60 ; //mumdando o valor da variavel segundo para mostrar na saida
        
        contador = possibilidades - 1 ; //para comecar pelo primeiro inteiro menos q possibilidades
        while(contador > 0){ //esse loop calcula "possibilidades" fatorial 123
        possibilidades = possibilidades * contador ; //um acumulador de multiplicacoes na variavel possibilidades
        contador-- ; //nesse caso a variavel contador serve tanto para contar o loop quanto para multiplicar sucessivamente possibilidades e calcular seu fatorial
        }
        
        volume = 4 * PI * raio*raio*raio / 3; //calculo do volume do radar

        printf("Relatorio da Missao %i\n", contadormissao) ; //organizar as saidas: colocar os relatorios das missoes
        printf("Volume do Radar: %.3f\n", volume) ; //dar a saida do volume (utilizamos %.3f para truncar a quantidades de casas decimais depois da virgula para 3)
        printf("Tempo de Voo: %i hora(s), %i minuto(s) e %i segundo(s)\n" 
            , hora, minuto, segundo)  ; //saida do tempo usando os calculos de hora minuto e segundo
        printf("Combinacoes de Rota: %lld\n", possibilidades) ; //saida das combinacoes
        
        if(possibilidades <= 30000){ //fazer a classificacao das rotas
        printf("Classificacao: Rota Padrao\n");}
        else { //para o caso que as combinacoes ultrapassem 30000
        printf("Classificacao: Rota Complexa\n") ; }   
        
        if(possibilidades < __UINT16_MAX__ ){ //para caso o valor de possibilidades caiba dentro de um unsigned short                
            printf("Memoria: Variavel de rotas alocada com %zu bytes.\n", sizeof(short)) ;
        }       
        else if(possibilidades < __UINT32_MAX__){ //para caso o valor de possibilidades caiba dentro de um unsigned int, mas nao em um unsigned short
            printf("Memoria: Variavel de rotas alocada com %zu bytes.\n", sizeof(int)) ;
        }
        else{     //para caso o valor de possibilidades caiba dentro de um unsigned long long, mas nao em um unsigned int
            printf("Memoria: Variavel de rotas alocada com %zu bytes.\n", sizeof(long long)) ;
        }

        if(missoes > 1){ //para separar os relatorios das missoes (menos na ultima)
            printf("\n") ; 
        }

        contadormissao++ ; //para mudar o numero da missao na saida
        missoes-- ; //para rodar o loop
    } 

    return 0; 
}