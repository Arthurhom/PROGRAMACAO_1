#include <stdio.h>

void main() {

    short soma = 0;
    short matriz[5][5], i=0, j=0;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("\ndigite o %hdo numero da %hda coluna: ", i+1, j+1);
            scanf("%hd", &matriz[i][j]);
        }
    }

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%hd\t", matriz[i][j]);
            if (i == j)    /*diagonal principal*/
                soma = soma + matriz[i][j];
            if (i + j == 4)    /*diagonal secundaria*/
                soma = soma + matriz[i][j];
        }
        printf("\n"); 
    }          

    soma = soma - matriz[2][2]; /*elimina soma duplicada do elemento central da matriz*/
    printf("\na soma das diagonais da matriz e e: %hd ", soma);
}
