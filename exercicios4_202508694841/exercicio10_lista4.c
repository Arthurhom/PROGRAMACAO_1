#include <stdio.h>
#include <stdlib.h> /* biblioteca para importar a funcao rand e srand */
#include <time.h> /* biblioteca para importar a funcao time  */

int main() {
    short numero, chute, tentativas = 0;

    srand(time(NULL));  /* semente para gerar numero aleatório diferente a cada execucao, com base no relogio do computador, garantindo numeros sempre diferentes a cada execucao, 
	srand consulta rand como parametro apos isso */
    numero = rand() % 30 + 1;  /* numero entre 1 e 30 */

    printf("Adivinhe o numero entre 1 e 30!\n\n");

    do {
        printf("Seu chute e: ");
        scanf("%hd", &chute);
        tentativas++;

        if (chute < numero) {
            printf("Muito baixo!tente um numero maior\n");
        } 
		 else if (chute > numero) {
             printf("Muito alto!tente um numero menor\n");
         } 
		  else {
              printf("\ voce acertou em %hd tentativa(s)!\n", tentativas);
          }

    } while (chute != numero);

    return 0;
}
