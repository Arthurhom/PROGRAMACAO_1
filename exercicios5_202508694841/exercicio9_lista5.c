#include <stdio.h>

void main()
{

    short numeros[8], multiplicador;

    for (short i = 0; i < 8; i++)
    {
        printf("digite o %hdo numero: ", i + 1);
        scanf("%hd", &numeros[i]);
        printf("digite o multiplicador: ");
        scanf("%hd", &multiplicador);
    }
    printf("o vetor de numeros multiplicados e: \n");

    for (short i = 0; i < 8; i++)
    {
        numeros[i] = numeros[i] * multiplicador;
        printf("%hd\t", numeros[i]);
    }
    
}

