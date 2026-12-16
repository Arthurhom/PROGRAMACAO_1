#include <stdio.h>


void main() {
	
    short numero=0,positivos=0,negativos=0,soma_negativos=0,soma_positivos=0,cont=0,neutros=0;
	
	
	while(cont <= 15) {
		
		cont++;
		printf("digite o numero: ");
		scanf("%hd", &numero);
		
		if (numero < 0) {
			negativos++;
			soma_negativos = soma_negativos + numero;
			
		}
		if (numero > 0) {
			positivos++;
			soma_positivos = soma_positivos + numero;
		}
		if (numero == 0) {
			neutros++;
		}
	}
	printf("os numeros negativos sao: %hd e a soma deles e: %hd\n", negativos, soma_negativos);
	printf("os numeros positivos sao: %hd e a soma deles e: %hd\n", positivos, soma_positivos);
	printf("zeros: %hd", neutros);	
}

