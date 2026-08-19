#include <stdio.h>

void main() {
    double salario_fixo, total_vendas, comissao, salario_total;


    printf("Digite o salario fixo: R$ ");
    scanf("%lf", &salario_fixo);

    printf("Digite o total de vendas: R$ ");
    scanf("%lf", &total_vendas);

    if (total_vendas <= 1500.00) {
        comissao = total_vendas * 0.03;
    } 
	 else {
        comissao = (1500.00 * 0.03) + ((total_vendas - 1500.00) * 0.05);
     }

    salario_total = salario_fixo + comissao;

    printf("Salario fixo: %.2f\n", salario_fixo);
    printf("Comissao: %.2f\n", comissao);
    printf("Salario total: %.2f\n", salario_total);


}

