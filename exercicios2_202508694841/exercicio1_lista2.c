#include <stdio.h>
  int main() {
    int numero,antecessor,sucessor;
   
    printf("Digite um numero:");
    scanf("%d", &numero);
       
   
    antecessor = numero - 1;
    printf("antecessor do numero:%d\n", antecessor);
   
    sucessor = numero + 1;
    printf("sucessor do numero:%d\n", sucessor);

    return 0;
   
   }
