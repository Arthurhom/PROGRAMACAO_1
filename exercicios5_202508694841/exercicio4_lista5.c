#include <stdio.h>

int main() {
    short numeros[12], menor;

    for (short i = 0; i < 12; i++) {
        printf("\nDigite o %hdo numero: ", i + 1);
        scanf("%hd", &numeros[i]);
    }

    menor = numeros[0];
    for (short i = 1; i < 12; i++) {
        if (numeros[i] < menor) {
            menor = numeros[i];
        }
    }

    printf("\nO menor numero do vetor e: %hd\n", menor);
    return 0;
}
	