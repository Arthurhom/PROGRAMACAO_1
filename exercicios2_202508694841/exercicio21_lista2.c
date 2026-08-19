#include <stdio.h>

void main() {
    double a, b, c;

    printf("Digite o lado A: ");
    scanf("%lf", &a);
    printf("Digite o lado B: ");
    scanf("%lf", &b);
    printf("Digite o lado C: ");
    scanf("%lf", &c);


    if (a < b + c && b < a + c && c < a + b) {

        if (a == b && b == c) {
            printf("Triangulo equilatero\n");

        } 
		 else if (a == b || b == c || a == c) {
            printf("Triangulo isoceles\n");

         } 
		  else {
             printf("Triangulo escaleno\n");
          }

    } 
	 else {
         printf("\nOs lados informados nao formam um triangulo valido!\n");
     }
 
}
