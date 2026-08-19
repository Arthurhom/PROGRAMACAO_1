#include <stdio.h>

void main() {
    short numeros[10];
    short i, posicao, n = 10;

    for (i = 0; i < 10; i++) {
        printf("Digite o %hd numero: ", i + 1);
        scanf("%hd", &numeros[i]);
    }

    printf("\ndigite a posicao que quer remover de 1 a 10: ");
    scanf("%hd", &posicao);
    posicao--; /*encaixa o valor informado no vetor*/

    if (posicao < 0 || posicao >= n) {
        printf("Posicao invalida.\n");
    } 
     else {
         for (i = posicao; i < n - 1; i++) /*posicoes a partir da posicao informada sao sobrescritas*/
             numeros[i] = numeros[i + 1];
         n--;
        
         for (i = 0; i < n; i++)
             printf("%hd\t", numeros[i]);
         printf("\n");
     }
}
	
	