#include <stdio.h>
#include <stdlib.h>

/* run this program using the console pauser or add your own getch, system("pause") or input loop */

int main() {
	
	float salario, novosalario;
	int percentual;
	
	printf("digite seu salario atual\n");
	scanf("%f", &salario);
	
	printf("digite o percentual de aumento\n");
	scanf("%d", &percentual);
	
	
	novosalario = salario + ((salario*percentual/100.0));
	
	printf("seu novo salario e:%.2f", novosalario);
	

	return 0;
}
