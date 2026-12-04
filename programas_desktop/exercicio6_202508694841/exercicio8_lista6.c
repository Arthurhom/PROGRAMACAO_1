#include <stdio.h>

void main() {
	
     short soma = 0;


	short matriz[3][3], i=0, j=0;
	
	for(i=0; i < 3; i++) {
		for(j=0; j < 3; j++) {
			printf("\ndigite o %hdo numero da %hda coluna: ", i+1, j+1);
			scanf("%hd", &matriz[i][j]);
		    }
        }
	
	    for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
            printf("%hd\t", matriz[i][j]);
            soma = soma + matriz[i][j];
            }
            printf("\n");
    }
    printf("\na soma da matriz e: %hd ", soma);
}	
