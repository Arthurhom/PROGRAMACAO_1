#include <stdio.h>

int main() {

  int numero,n_divisores = 0;

  printf("digite um numero : ");
  scanf("%d", &numero);
  
  for (int divisor = 1; divisor <= numero; divisor++) {
   	
	   if (numero % divisor == 0) {
	   	   n_divisores++;
	   }
   }
   
    if (n_divisores == 2) {
            printf("%d e primo!\n", numero);
    }
    else {
	
        printf("%d nao e primo!\n", numero);
   }
 return 0;  
}

