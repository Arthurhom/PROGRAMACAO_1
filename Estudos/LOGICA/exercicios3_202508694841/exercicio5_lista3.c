#include <stdio.h>

int main() {
    short numero1, numero2, menor, maior;

    printf("digite o primeiro numero: ");
    scanf("%hd", &numero1);

    printf("digite o segundo numero: ");
    scanf("%hd", &numero2);

    if (numero1 == numero2) {
        printf("ERRO: numeros sao iguais\n");
        return 1;
    }

    if (numero1 > numero2) {
        maior = numero1;
        menor = numero2;
    } 
	 else {
         maior = numero2;
         menor = numero1;
     }
    
    if (maior == menor + 1) {
		    printf ("ERRO: intervalo entre numeros nao existe");
		    return 1;
    }
    while (menor <= maior) {
    	
        if (menor % 2 == 0) {
            printf("%hd\t", menor);
        
        }
        menor++;
    }

    return 0;
}
