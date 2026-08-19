#include <stdio.h>

int main() {
    short numeros[20], pares = 0, impares = 0;

    for (short i = 0; i < 20; i++) {
        printf("\nDigite o %hdo numero: ", i + 1);
        scanf("%hd", &numeros[i]);
        if (numeros[i] % 2 == 0) {
            pares++;
        }
         else {
            impares++;
         }
    }
    printf("\nQuantidade de numeros pares: %hd\n", pares);
    printf("\nQuantidade de numeros impares: %hd\n", impares);
    return 0;
   
}