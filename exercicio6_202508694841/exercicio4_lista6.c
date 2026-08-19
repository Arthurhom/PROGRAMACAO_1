#include <stdio.h>

void main() {
    short numeros[5];

    for (short i = 0; i < 5; i++) {
        printf("\nDigite o %hdo numero: ", i + 1);
        scanf("%hd", &numeros[i]);
    }
    printf("\nOrdem inversa e: ");
    for (short i = 4; i >= 0; i--) {
        printf("%hd\t", numeros[i]);
    }
}