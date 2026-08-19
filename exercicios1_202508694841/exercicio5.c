#include <stdio.h>
#include <stdlib.h>

int main() {
	
	float salariobruto, gratificacao, imposto, salarioliquido;
	
    printf("digite seu salario bruto:\n");
    scanf("%f", &salariobruto);

    gratificacao = salariobruto * 0.05;
    imposto      = salariobruto * 0.07;
    salarioliquido = salariobruto + gratificacao - imposto;

    printf("seu salario liquido e:%.2f\n", salarioliquido);

    return 0;
}

