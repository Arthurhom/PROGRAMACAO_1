#include <stdio.h>

void main() {
    int macas;
    float custo_total;

    printf("Digite o numero de macas compradas: ");
    scanf("%d", &macas);
    
    
    if (macas < 12) {
        custo_total = macas * 1.30;
    } 
	 else {
        custo_total = macas * 1.00;
     }

    printf("Custo total da compra: %.2f\n", custo_total);
    
}
