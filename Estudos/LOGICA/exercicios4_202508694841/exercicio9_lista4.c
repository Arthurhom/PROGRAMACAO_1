#include <stdio.h>

int main() {
    int n, positivos = 0, negativos = 0, zeros = 0;
    short quantidade;

   printf("quantos numeros voce quer digitar? ");
   scanf("%d", &quantidade);
    
   if(quantidade <= 10000) {

    for (int i = 1; i <= quantidade; i++) {
        printf("Entre com o %do numero: ", i);
        scanf("%hd", &n);

        if (n > 0) {
            positivos++;
        } 
		 else if (n < 0) {
             negativos++;
         } 
		  else {
              zeros++;
          }
    }
   }
     else {
    	 printf("ERRO: quantidade muito grande de numeros");
    	 return 1;
     }
    printf("positivos: %d\n", positivos);
    printf("negativos: %d\n", negativos);
    printf("zeros:     %d\n", zeros);

    return 0;
}
