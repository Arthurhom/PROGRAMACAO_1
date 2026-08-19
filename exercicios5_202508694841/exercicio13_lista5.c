void main() {
    short vetor[10], i, j, troca;
    
 
    for (i = 0; i < 10; i++) {
        printf("Digite o %d numero: ", i + 1);
        scanf("%hd", &vetor[i]);
    }
    
    for (i = 0; i < 9; i++) { /* a medida que o contador (i) anda o contador (j) vem logo atras (-1) realizando as trocas */
        for (j = 0; j < 9 - i; j++) {
            if (vetor[j] > vetor[j + 1]) { /* se o proximo valor for menor que o ultimo, o valor maior 
                                           passara para a posicao do menor */

                troca = vetor[j];

                vetor[j] = vetor[j + 1];
                
                vetor[j + 1] = troca;
            }
        }
    }
 
    printf("\no vetor ordenado e:");
    for (i = 0; i < 10; i++) {
        printf("%d ", vetor[i]);
    }
}