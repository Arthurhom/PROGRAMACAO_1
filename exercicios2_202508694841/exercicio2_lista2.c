#include <stdio.h>
  
  void main() {
  	
    int lado1,lado2,area;
   
    printf("valor de um lado:");
    scanf("%d", &lado1);
    
    printf("valor de um lado:");
    scanf("%d", &lado2);
       
   if (lado2 <= 0.0 || lado1 <= 0.0) {
   	printf("valor invalido para um retangulo");
   }
    else if (lado1 == lado2) {
     printf("quadrado!\n");
     area = lado1 * lado2;
     printf("area do quadrado e:%d\n", area);
	}
	 else {
      area = lado1 * lado2;
	  printf("a area do retangulo e:%d\n", area);	
	 }
   }
