#include <stdio.h>

int main() {
    double salario,novosalario;
    int reajuste;
    

    printf("Digite seu salario: ");
    scanf("%lf", &salario);

    printf("Digite o percentual de reajuste: ");
    scanf("%d", &reajuste);

    novosalario = salario + (salario * reajuste / 100);

    printf("Seu novo salario e: %.2f", novosalario);

    return 0;
}
