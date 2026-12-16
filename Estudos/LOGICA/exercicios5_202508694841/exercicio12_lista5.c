#include <stdio.h>

void main() {
	short A, B, comum = 0;
    
    printf("digite tamanho dos vetor A: ");
    scanf("%hd", &A);
    
    printf("digite tamanho dos vetor B: ");
    scanf("%hd", &B);
	
    short vetor_A[A], vetor_B[B];
	
	for(short i=0; i<A; i++) {
		printf("digite o %hdo numero do vetor A: ", i+1);
        scanf("%hd", &vetor_A[i]);
    }
    for(short i=0; i<B; i++) {
        printf("digite o %hdo numero do vetor B: ", i+1);
        scanf("%hd", &vetor_B[i]);
    }
    printf("\nelementos em comum nos vetores A e B: ");

    for (short i = 0; i < A; i++) {
        for (short j = 0; j < B; j++) {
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
