#include <stdio.h>

int main() {
    short numeros[15], maior;

    for (short i = 0; i < 15; i++) {
        printf("\nDigite o %hdo numero: ", i + 1);
        scanf("%hd", &numeros[i]);
    }

    maior = numeros[0];
    for (short i = 1; i < 15; i++) {
        if (numeros[i] > maior) {
            maior = numeros[i];
        }
    }

    printf("\nO maior numero do vetor e: %hd\n", maior);
    return 0;
}