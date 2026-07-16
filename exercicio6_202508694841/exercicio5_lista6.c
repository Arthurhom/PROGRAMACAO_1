#include <stdio.h>

int main() {
    short numeros[10], negativos = 0, positivos = 0, zeros = 0;

    for (short i = 0; i < 10; i++) {
        printf("\nDigite o %hdo numero: ", i + 1);
        scanf("%hd", &numeros[i]);
        if (numeros[i] > 0) {
            positivos++;
        } 
         else if (numeros[i] < 0) {
             negativos++;
            }
             else {
                 zeros++;
             }
    }
    printf("\nQuantidade de numeros positivos: %hd", positivos);
    printf("\nQuantidade de numeros negativos: %hd", negativos);
    printf("\nQuantidade de numeros zeros: %hd", zeros);
    
}