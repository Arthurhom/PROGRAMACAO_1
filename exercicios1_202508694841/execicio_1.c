#include <stdio.h>
#include <stdlib.h>

/* run this program using the console pauser or add your own getch, system("pause") or input loop */

void main() {
	
	float n1, n2, n3, n4, resultado;
	
	printf("digite o valor de n1:\n");
	scanf("%f", &n1);
	
	printf("digite o valor de n2:\n");
	scanf("%f", &n2);
	
	printf("digite o valor de n3:\n");
	scanf("%f", &n3);
	
	printf("digite o valor de n4:\n");
	scanf("%f", &n4);
	
	resultado = n1+n2+n3+n4;
	
	printf("A soma e: %.2f", resultado);
	
	
}
