#include <stdio.h>
#include <string.h>

void main() {
    int n;
    char str[10];

    printf("Entre com um numero: ");
    scanf("%d", &n);

    sprintf(str, "%d", n);  /* sprintf converte um numero em string */

    int inicio = 0; /* inicia no primeiro digito */
    int fim = strlen(str) - 1; /* inicia no ultimo digito */
    int palindromo = 1;

    do {
        if (str[inicio] != str[fim]) {  /* [] representa uma array, no caso uma string, 
		se a string fim da esquerda para a direita nao for igual a string inicio da direita para a esquerda, nao e um palindromo */
            palindromo = 0;
            printf(" nao e um palindromo\n" );
            break;
        }
        inicio++; 
        fim--;
    } 
	while (inicio < fim);

    if (palindromo) {
        printf(" e um palindromo\n" );
    } 
}
