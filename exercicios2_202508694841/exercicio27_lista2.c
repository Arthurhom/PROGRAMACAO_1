#include <stdio.h>
#include <string.h>

int main() {
    char nome[20];
    int quantidade;
    double preco, total, desconto, total_pagar;

    printf("descricao do produto: ");
    scanf(" %s", nome);

    printf("quantidade adquirida: ");
    scanf("%d", &quantidade);

    printf("preco unitario: ");
    scanf("%lf", &preco);

    total = quantidade * preco;

    if (quantidade <= 5) {
        desconto = total * 0.02;
    }
     else if (quantidade <= 10) {
         desconto = total * 0.03;
     }
      else {
         desconto = total * 0.05;
      }

    total_pagar = total - desconto;

    printf("produto : %s\n", nome);
    printf("quantidade  : %d\n", quantidade);
    printf("preco unitario:  %.2f\n", preco);
    printf("total :  %.2f\n", total);
    printf("desconto :  %.2f\n", desconto);
    printf("total a pagar :  %.2f\n", total_pagar);

    return 0;
}
