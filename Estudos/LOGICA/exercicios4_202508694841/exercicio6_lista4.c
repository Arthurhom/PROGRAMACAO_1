#include <stdio.h>

void main() {
	
	short n, maior, menor;
	
	printf("entre com o 1o numero: ");
	scanf("%hd", &n);
	maior = n;
	menor = n;
	
	for (short i = 1; i < 10; i++) {
		
		printf("entre com o %do numero: ", i+1);
		scanf("%hd", &n);
		
		if (n > maior ) {
			maior = n;
		}
		if (n < menor) {
			menor = n;
		}
		
	}
	printf("\no maior numero e %hd e o menor e %hd", maior, menor);	
}
