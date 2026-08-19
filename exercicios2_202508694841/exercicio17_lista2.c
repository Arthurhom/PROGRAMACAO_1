#include <stdio.h>
   
    int main() {
        int a, b, c, d, e, maior;
   
        printf("Digite 5 valores: ");
        scanf("%d %d %d %d %d", &a, &b, &c, &d, &e);
        
        maior = a;
       if (b > maior) {
           maior = b;
       }
       if (c > maior) {
           maior = c;
       }
       if (d > maior) {
           maior = d;
       }
       if (e > maior) {
       maior = e;
       }          
  
       printf("O maior valor e: %d\n", maior);
  
       return 0;
   }
