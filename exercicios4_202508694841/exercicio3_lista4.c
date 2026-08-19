#include <stdio.h>

int main() {
    int opcao;
    int contador = 1;  

    for (;;) {  /* loop vazio com o intuito de sair apenas quando a opcao 0 e chamada! */

        printf("\n            MENU       \n");
        printf("*******************************\n");
        printf("|   1 - Bem-Vindo             |\n");
        printf("|   2 - Mostrar contador      |\n");
        printf("|   3 - Soma e Sub            |\n");
        printf("|   4 - Multi e Div           |\n");
        printf("|   0 - Sair                  |\n");
        printf("*******************************\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("\nOpa! Bem-vindo!\n");
                break;

            case 2:
                contador++;
                printf("\nContador atual: %d\n", contador);
                break;

            case 3: {
                float n1, n2, n3;
                printf("Digite o primeiro numero: ");
                scanf("%f", &n1);   
                printf("Digite o segundo numero: ");
                scanf("%f", &n2);
                n3 = n1 + n2;
                printf("\nA soma de %.2f com %.2f e: %.2f\n", n1, n2, n3);
                n3 = n1 - n2;
                printf("\nA subtracao de %.2f com %.2f e: %.2f\n", n1, n2, n3);
                break;
            }

            case 4: {
                float num1, num2, num3;
                printf("Digite o primeiro numero: ");
                scanf("%f", &num1);
                printf("Digite o segundo numero: ");
                scanf("%f", &num2);
                num3 = num1 * num2;
                printf("\nA multiplicacao de %.2f com %.2f e: %.2f\n", num1, num2, num3);
                num3 = num1 / num2;
                printf("\nA divisao de %.2f com %.2f e: %.2f\n", num1, num2, num3);
                break;
            }

            case 0:
                printf("\nSaindo apos %d operacoes.\n", contador + 1);
                return 0;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    }

    return 0;
}
