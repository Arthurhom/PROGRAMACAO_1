#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main() {
    

	short matriz1[4][4],matriz2[4][4],i=0, j=0, k=0;
    int matrizR[4][4];

    srand(time(NULL));
	
	for(i=0; i < 4; i++) {
		for(j=0; j < 4; j++) {
            matriz1[i][j] = rand() % 100;
            printf("%hd\t", matriz1[i][j]);
		    }
            printf("\n");

        }
    printf("\n\n");    
    for(i=0; i < 4; i++) {
		for(j=0; j < 4; j++) {
            matriz2[i][j] = rand() % 100;
            printf("%hd\t", matriz2[i][j]);
		    }
            printf("\n");
    
    }
    printf("\n\nresultante e:\n\n");
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            matrizR[i][j] = 0;
            for (k = 0; k < 4; k++) {
                matrizR[i][j] = matrizR[i][j] + (matriz1[i][k] * matriz2[k][j]); /*cada posicao K da nova matriz e obtido por meio do elemento i da 
                                                                                  primeira matriz  e elemento j da segunda matriz*/
            }
            printf("%d\t", matrizR[i][j]);
        }
        printf("\n");
    }
    
}	
