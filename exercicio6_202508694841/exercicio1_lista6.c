#include <stdio.h>

void main() {
	
     short vetor, soma = 0;
     float media;

     printf("digite a quantidade de numeros: ");
     scanf("%hd", &vetor);


	short numeros[vetor], i=0;
	
	for(;i<vetor;i++) {
		printf("\ndigite o %hdo numero: ", i+1);
        scanf("%hd", &numeros[i]);
        }
    
	for(i=0; i < vetor; i++) {
        printf("%hd\t", numeros[i]);
        soma = soma + numeros[i];
    }
    media = (float)soma / vetor;
    printf("\na media e: %.2f ", media);
}	
