#include <stdio.h>

void main() {

  int i = 1;
  float soma = 0, media, numero;
  
  printf("Digite 0 se quiser tenminar o programa\n");
  
   for(i=1; numero != 0; i++) {
   	
    printf("Digite um numero: ");
    scanf("%f", &numero);
    
	 soma = soma + numero;
	 media = soma / i;

   }
   
   printf("Media dos %d numeros: %.2f\n", i-1, media);
}

