#include <stdio.h>

int main() {
    int total, brancos, nulos, validos;
    double perc_brancos, perc_nulos, perc_validos;


    printf("\nTotal de eleitores : ");
    scanf("%d", &total);

    printf("Votos brancos      : ");
    scanf("%d", &brancos);

    printf("Votos nulos        : ");
    scanf("%d", &nulos);

    validos = total - brancos - nulos;

    printf("Votos validos: %d ", validos);

    if (total <= 0) {
        printf("\nErro: total de eleitores deve ser maior que zero!\n");
        return 1;
    }


    perc_brancos = (brancos  * 100.0) / total;
    perc_nulos   = (nulos    * 100.0) / total;
    perc_validos = (validos  * 100.0) / total;

    printf("\n\n- RESULTADO -\n");
    printf("\nTotal de eleitores : %d\n", total);
    printf("\n");
    printf(" Brancos,votos:%d  %.2lf%% \n", brancos, perc_brancos);
    printf(" Nulos,votos:%d  %.2lf%% \n", nulos,   perc_nulos);
    printf(" Validos,votos:%d  %.2lf%% \n", validos, perc_validos);
    printf("\n");

    return 0;
}
