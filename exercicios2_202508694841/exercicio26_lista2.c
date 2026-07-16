#include <stdio.h>

void main() {
    double n1, n2;

    printf("digite o primeiro numero: ");
    scanf("%lf", &n1);

    printf("digite o segundo numero: ");
    scanf("%lf", &n2);

    if (n1 == n2) {
        printf("numeros iguais\n");
    }
     else if (n1 > n2) {
         printf("primeiro e maior\n");
     }
      else {
          printf("segundo maior\n");
      }
    
}
