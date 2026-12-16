#include <stdio.h>

int main() {
    double ValorBaseCarro, ValorFinalCarro;
    

    printf("Digite o valor do carro em si: ");
    scanf("%lf", &ValorBaseCarro);

    ValorFinalCarro = ValorBaseCarro + (ValorBaseCarro * 0.73); 

    printf("O valor final do carro e: %.2f", ValorFinalCarro);

    return 0;
}
