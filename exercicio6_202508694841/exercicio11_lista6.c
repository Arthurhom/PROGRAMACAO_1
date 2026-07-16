#include <stdio.h>

int main() {
    short vetor[10];
    short deslocamento, i, j;
    short auxiliar;
    
    for (i = 0; i < 10; i++) {
        printf("digite %hdo numero: ", i+1);
        scanf("%hd", &vetor[i]);
    }

    printf("\ndigite quantos numeros voce quer deslocar: ");
    scanf("%hd", &deslocamento);
    
    
    for (i = 0; i < deslocamento; i++) {
        auxiliar = vetor[9];            /*pega o ultimo elemento ...*/
        for (j = 9; j > 0; j--) {
            vetor[j] = vetor[j-1]; /*desloca todos os outros uma posição a direita a cada iteracao*/ 
        }
        vetor[0] = auxiliar;           // ... e o desloca para a o inicio do vetor a cada iteração
    }

    printf("\nnovo vetor rotacionado: ");
    for (i = 0; i < 10; i++) {
        printf("%hd\t", vetor[i]);
    }
    
}