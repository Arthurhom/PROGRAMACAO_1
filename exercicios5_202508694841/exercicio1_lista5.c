#include <stdio.h>

void main() {
	
	short numeros [10], i=0;
	
	for(;i<10;i++) {
		printf("digite o %hdo numero: ", i+1);
        scanf("%hd", &numeros[i]);
        }
    
	for(i=0; i < 10; i++) {
        printf("%hd\t", numeros[i]);
    }

}	
	
	
	

