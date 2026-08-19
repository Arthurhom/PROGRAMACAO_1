#include <stdio.h>

int main() {

  short divisor = 1,numero,n_divisores;

  printf("digite um numero maior que 100: ");
  scanf("%hd", &numero);
  
  if (numero > 100) {
  
  
   while(divisor <= numero) {
   	
	   if (numero % divisor == 0) {
	   	   n_divisores++;
	   }
       divisor++;
   }
   
    if (n_divisores == 2)
            printf("%d e primo!\n", numero);
    else
            printf("%d nao e primo!\n", numero);
   }
  
  else {
   	 printf("ERRO: numero menor que 100");
   	 return 1;
   }
 return 0;  
}
