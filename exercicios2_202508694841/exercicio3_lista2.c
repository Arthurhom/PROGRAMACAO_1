#include <stdio.h>
  
  void main() {
  	
    float temp_f,temp_c;
   
    printf("valor da temperatura em fahrenheit e:\n");
    scanf("%f", &temp_f);
    
    temp_c = (temp_f - 32.0) * (5.0/9.0);
    
    printf("temperatura em graus celsius e:%.2f\n", temp_c);
   }
