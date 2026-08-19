#include <stdio.h>
   void main() {
    char carac;
    int a = 1;
    int b = 1;
    
    printf("Digite um caractere:\n");
    scanf("%c", &carac);
    
     a = carac - a;
     printf("Antecessor na tabela ASCII: %c\n", a);
     b = carac + b;
     printf("Sucessor na tabela ASCII: %c\n", b);

    }
