#include <stdio.h>


int main() {
	
	short n,cont=2;
	int a=0,b=1,prox=1;
	
	
	
	printf("digite o posicao dentro da cadeia fibonacci: ", n);
	scanf("%hd", &n);
	
	if (n == 0) { 
		printf("na posicao 0 esta o numero 0 na sequencia fibonacci!");
	}
	else {
		
	 while(cont <= n) {
		
		 if (n <= 2) {
			  prox = cont-1;
		 }
		
		  else {
		     prox = b + a;
		     a=b;
		     b = prox ;
		  }
	  cont++;
	 }
	printf("na posicao %hd esta o numero %d na sequencia fibonacci!", n, prox);
	return 0;
   }
}
