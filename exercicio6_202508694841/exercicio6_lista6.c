#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main() {
    short numeros[10];
    short soma = 0;

    srand(time(NULL));

    for (short i = 0; i < 10; i++) {
        numeros[i] = (rand() % 100) + 1;
    }
    
    for (short i = 0; i < 10; i++) {
        printf("%d\t", numeros[i]);
        soma = soma + numeros[i];
    }

    printf("\nsoma dos elementos e: %d", soma);
}