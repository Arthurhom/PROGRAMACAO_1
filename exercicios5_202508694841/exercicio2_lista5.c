#include <stdio.h>

void main()
{

    short numeros[8], soma = 0;

    for (short i = 0; i < 8; i++)
    {
        printf("digite o %hdo numero: ", i + 1);
        scanf("%hd", &numeros[i]);
    }

    for (short i = 0; i < 8; i++)
    {
        printf("%hd\t", numeros[i]);
        soma = soma + numeros[i];
    }
    printf("\nsoma: %hd", soma);
}

