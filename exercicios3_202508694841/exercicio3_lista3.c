#include <stdio.h>

int main() {

  short divisor = 1,numero;

  printf("digite um numero maior que 20: ");
  scanf("%hd", &numero);
  
  if (numero >= 20) {
  
  
   while(divisor <= numero) {
   	
	   if (numero % divisor == 0) 
	    printf("%d\t", divisor);
        divisor++;
   }
 } 
  else {
   	 printf("ERRO: numero menor que 20");
   	 return 1;
   }
 return 0;  
}

