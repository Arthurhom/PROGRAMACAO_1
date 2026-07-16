#include <stdio.h>
#include <math.h>
 
int main() {
    int a, b, opcao;

    printf("Digite o primeiro numero inteiro: ");
    scanf("%d", &a);
    printf("Digite o segundo numero inteiro: ");
    scanf("%d", &b);
    
    printf("Escolha uma das opcoes abaixo\n");
	printf("1- Soma\n");
    printf("2- Diferenca\n");
    printf("3- Produto\n");
    printf("4- Divisao\n");
    printf("5- Resto da divisao\n");
    printf("6- Potencia\n");
    printf("7- Raiz quadrada de cada numero\n");
    scanf("%d", &opcao);
 
        switch (opcao) {
            case 1:
                printf("Resultado = %d", a + b);
                break;
 
            case 2:
                printf("Resultado = %d", a - b);
                break;
 
            case 3:
                printf("Resultado = %d ", a * b);
                break;
 
            case 4:
                if (b == 0) {
                    printf("Erro: divisao por zero nao e permitida!\n");
                } else {
                    printf("Resultado: %lf ",(double)a / b);
                }
                break;
 
            case 5:
                if (b == 0) {
                    printf("Erro: resto por zero nao e permitido!\n");
                } else {
                    printf("Resultado = %d",a % b);
                }
                break;
 
            case 6:
                printf("Resultado: %d ",pow(a, b));
                break;
 
            case 7:
                if (a < 0 || b < 0) {
                    if (a < 0)
                        printf("Erro: raiz de numero negativo (%d)", a);
                    if (b < 0)
                        printf("Erro: raiz de numero negativo (%d)", b);
                } else {
                    printf("Raiz quadrada de %d = %.2f\n", a, sqrt(a));
                    printf("Raiz quadrada de %d = %.2f\n", b, sqrt(b));
                }
                break;
 
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
 
    return 0;
}
 
