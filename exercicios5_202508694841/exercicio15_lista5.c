#include <stdio.h>
#include <stdbool.h>

int main() {
    short vetor[20], i, j, cont; 
    bool repetido;

    for (i = 0; i < 20; i++) {
        printf("Digite o %d numero: ", i + 1);
        scanf("%hd", &vetor[i]);
    }

    for (i = 0; i < 20; i++) {
        repetido = false;
        for (j = 0; j < i; j++) {       /* j armazena o valor da sua posiçao a medida que i encontra armazena uma nova posicao */
            if (vetor[j] == vetor[i]) {
                repetido = true;
                break;
            }
        }

        if (repetido) 
        continue;
            
        cont = 1;
        
        for (j = i + 1; j < 20; j++) { /*incrementa o contador a cada valor igual encontrado*/
            if (vetor[j] == vetor[i])
                cont++;
        }

        printf("%hd aparece %d vez(es)\n", vetor[i], cont);
    }

    return 0;
}