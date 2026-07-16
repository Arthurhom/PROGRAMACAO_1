#include <stdio.h>

int main() {
    short numeros[20], pares = 0;

    for (short i = 0; i < 20; i++) {
        printf("\nDigite o %hdo numero: ", i + 1);
        scanf("%hd", &numeros[i]);
        if (numeros[i] % 2 == 0) {
            pares++;
        }
    }

    printf("\nQuantidade de numeros pares: %hd\n", pares);
    return 0;
}