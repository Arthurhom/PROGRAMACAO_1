#include <stdio.h>

void main() {
	
	short vetor_A[5], vetor_B[5],vetor_C[10];
	
	for(short i=0; i<5; i++) {
		printf("digite o %hdo numero do vetor A: ", i+1);
        scanf("%hd", &vetor_A[i]);

        printf("digite o %hdo numero do vetor B: ", i+1);
        scanf("%hd", &vetor_B[i]);
        }
    
	for(short i=0; i < 5; i++) { /*concatenação dos vetores*/
        vetor_C[i] = vetor_A[i]; /*primeiros elememntos recebem  vetor A*/
        vetor_C[i+5] = vetor_B[i]; /*ultimos 5 elememntos recebem vetor B*/
    }
    printf("os elementos de C sao:\n"); 

    for(short i=0; i < 10; i++) { 
        printf("%hd\t", vetor_C[i]);
    }

}	