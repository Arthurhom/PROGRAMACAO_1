#include <stdio.h>

void main() {
    short numeros[10], encontrado = 0;

    for (short i = 0; i < 10; i++) {
        printf("\nDigite o %hdo numero: ", i + 1);
        scanf("%hd", &numeros[i]);
        if (numeros[i] == 10) {
            printf("\nnumero 10 encontrado na posicao %hd\n", i);
            encontrado++;
        }
         else {
            printf("\nnumero 10 nao encontrado \n");
         }
    }
    printf("\ntotal de numeros 10 encontrados: %hd\n", encontrado);
}
