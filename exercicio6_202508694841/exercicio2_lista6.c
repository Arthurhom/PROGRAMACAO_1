#include <stdio.h>

void main() {
	
     short numeros[15],i, maior = numeros[0], menor = numeros[0];


    while(i<15) {
     printf("digite a quantidade de numeros: ");
     scanf("%hd", &numeros[i]);
     i++;
    }

	short j=1;

    while(j<15) {
    	if(numeros[j] < menor) {
    		menor = numeros[j];
    	}
    	if(numeros[j] > maior) {
    		maior = numeros[j];
    	}
    	j++;
    }

    printf("O menor numero e: %hd\n", menor);
    printf("O maior numero e: %hd\n", maior);
	
}	
