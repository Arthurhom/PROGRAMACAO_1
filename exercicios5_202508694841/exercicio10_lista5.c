#include <stdio.h>

void main() {
	
	short vetor_A[10], vetor_B[10], i=0;
	
	for(;i<10;i++) {
		printf("digite o %hdo numero: ", i+1);
        scanf("%hd", &vetor_A[i]);
        }
    
	for(i=0; i < 10; i++) {
        vetor_B[i] = vetor_A[i];
        printf("%hd\t", vetor_B[i]);
    }

}	