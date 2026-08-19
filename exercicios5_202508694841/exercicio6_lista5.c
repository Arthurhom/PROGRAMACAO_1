#include <stdio.h>

void main()
{

    float numeros[10], soma = 0, media;

    for (short i = 0; i < 10; i++)
    {
        printf("digite o %hdo numero: ", i + 1);
        scanf("%f", &numeros[i]);
    }

    for (short i = 0; i < 10; i++)
    {
        printf("%.2f\t", numeros[i]);
        soma = soma + numeros[i];
        media = soma /(i+1);
    }
    printf("\nmedia: %.2f", media);
}

