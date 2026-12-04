#include <stdio.h>

void main() {
    short vetor_A[5], vetor_B[5], comum = 0;
	
	for(short i=0; i<5; i++) {
		printf("digite o %hdo numero do vetor A: ", i+1);
        scanf("%hd", &vetor_A[i]);
    }
    for(short i=0; i<5; i++) {
        printf("digite o %hdo numero do vetor B: ", i+1);
        scanf("%hd", &vetor_B[i]);
    }
    printf("\nelementos em comum nos vetores A e B: ");

    for (short i = 0; i < 5; i++) {
        for (short j = 0; j < 5; j++) {
            if (vetor_A[i] == vetor_B[j]) {
                
                short ja_tem = 0; /*nao deixa imprimir duplicatas*/
                for (short k = 0; k < i; k++) {
                    if (vetor_A[k] == vetor_A[i]) {
                        ja_tem = 1;
                        break;
                    }
                }

                if (ja_tem == 0) {
                    printf("%hd ", vetor_A[i]);
                    comum = 1;
                }
                break;
            }
        }
    }

    if (comum == 0)
        printf("nao existe elementos em comum.");
    printf("\n");
	
    }
 