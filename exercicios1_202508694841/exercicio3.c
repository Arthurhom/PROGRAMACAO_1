#include <stdio.h>
#include <stdlib.h>

/* run this program using the console pauser or add your own getch, system("pause") or input loop */

int main() {
	
	float salario, novosalario;
	
	printf("digite salario atual:\n");
	scanf("%f", &salario);
	
	novosalario = (salario*1.25);
	
	printf("seu novo salario e: %.2f ", novosalario);
	
	return 0;
}
