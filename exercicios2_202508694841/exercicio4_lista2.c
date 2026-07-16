#include <stdio.h>

void main() {

float nota1, nota2, nota3, media_final;
        
		printf("Digite a primeira nota:\n ");
        scanf("%f", &nota1);
       
        printf("Digite a segunda nota:\n ");
        scanf("%f", &nota2);
        
        printf("Digite a terceira nota:\n ");
        scanf("%f", &nota3);
        
        media_final = ((nota1 * 2 + nota2 * 3 + nota3 * 5) / 10);
        
        printf("sua media final e:%.1f\n", media_final);
    }
        
        
