#include <stdio.h>


int main() {
	
	short n,i=0;
	
	printf("entre com um numero maior que 30!: ");
	scanf("%hd", &n);
	
	
	if (n >= 30) {
		
	 while(i < n) {
	 	
	 	if (i % 2 == 0 || i % 7 == 0) {
            printf("%d ", i);
        }
        i++;
     }
    }
     else {
       printf("ERRO: numero menor que 30!");
	   return 1;
	  }
	return 0;	
}

