#include <stdio.h>
#include <stdlib.h>

/* run this program using the console pauser or add your own getch, system("pause") or input loop */

int main() {
	
	float nota1, nota2, nota3, media;
	
	printf("digite uma nota:\n");
	scanf("%f", &nota1);
	
	printf("digite uma nota:\n");
	scanf("%f", &nota2);
	
	printf("digite uma nota:\n");
	scanf("%f", &nota3);
	
	media = ((nota1 + nota2 + nota3)/3);
	
	printf("a media e:%.1f", media);
	
	
	
	
	return 0;
}
