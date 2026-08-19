#include <stdio.h>

int main() {
    double x,y;
    
	printf("Digite o valor de x e de y: ");
    scanf("%lf %lf", &x, &y); 

    if (x > 0 && y > 0) {
        printf("o ponto esta no primeiro quadrante\n");
    } 
	 else if (x < 0 && y > 0) {
        printf("o ponto esta no segundo quadrante\n");
     }
      else if (x < 0 && y < 0) {
            printf("o ponto esta no terceiro quadrante\n");
         }
        else if (x > 0 && y < 0) {
             printf("o ponto esta no quarto quadrante\n");
          }
          else if (x == 0 && y > 0) {
               printf("o ponto esta sobre o eixo X e acima do eixo Y\n");
            }
            else if (x == 0 && y < 0) {
                printf("o ponto esta sobre o eixo X e abaixo do eixo Y\n");
             }
             else if (y == 0 && x > 0) {
                 printf("o ponto esta sobre o eixo Y e a direita do eixo X\n");
              }
              else if (y == 0 && x < 0) {
                  printf("o ponto esta sobre o eixo Y e a esquerda do eixo X\n");
               }
               else {
                   printf("o ponto esta na origem\n");
                }
    return 0;
}

