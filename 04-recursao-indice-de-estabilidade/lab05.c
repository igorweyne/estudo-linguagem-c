#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Essa funcao calcula o indice de estabilidade (IE) de uma janela, usando recursao.
long long calculaIE( long long janela) { 

    // Casos base, para janelas de tamanho 0, 1 e 2 (evita que a recursao seja infinita).
    if (janela <= 2){
        return janela;
    }
    // Recursao, para janelas maiores que 2.
    else {
        janela = calculaIE(janela-1) + 2*calculaIE(janela-2) + 3*calculaIE(janela-3);
        return janela;
    }
}

int main(void)
{
    // Lendo o valor da janela, validando se é um numero inteiro e se é positivo.
    int janela;
    if (scanf("%d", &janela) != 1){ // Valida se eh um numero inteiro.
        printf("Entrada invalida");
        return EXIT_FAILURE;
    }
    if (janela < 0 ){ // Valida se eh um numero positivo.
        printf("Entrada invalida");
        return EXIT_FAILURE;
    }

    // Copia o valor calculado pela funcao para a variavel IE.
    long long IE = calculaIE(janela);

    // Verifica se o IE, e exibe a mensagem correspondente.
    if (IE <= 100000) {
        printf("%lld -> Estavel", IE);
    } else {
        printf("%lld -> Instavel: ligar propulsores", IE);
    }

    return EXIT_SUCCESS;
}