#include <stdio.h>

void main() {

  int i = 0;
  float soma = 0, media, numero;
  
   while(i < 10) {
   	
    printf("Digite o %do numero: ", i + 1);
    scanf("%f", &numero);
    
	 soma = soma + numero;
     i++;

   }
   
   media = soma / 10;
   printf("Media dos 10 numeros: %.2f\n", media);
}

