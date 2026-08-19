#include <stdio.h>

void main() {
    double numero;

    printf("Digite um numero: ");
    scanf("%lf", &numero);

    if (numero < 0) {
        printf("numero e negativo");
    } 
	 else if (numero > 0) {
         printf("numero e positivo");
     }
      else {
      	  printf("numero e zero");
	  }
}

