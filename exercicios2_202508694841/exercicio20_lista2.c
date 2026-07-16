#include <stdio.h>

int main() {
    float nota1, nota2, media;
    float nota_prova, media_final;


    printf("Digite a 1a nota: ");
    scanf("%f", &nota1);
    printf("Digite a 2a nota: ");
    scanf("%f", &nota2);

    media = (nota1 + nota2) / 2.0;

    printf("\nMedia: %.2f\n", media);

    if (media >= 7.0) {

        printf("Situacao: APROVADO\n");
        printf("Nota Final: %.2f\n", media);

    } 
	 else {

         printf("Media insuficiente. Voce devera realizar a prova final.\n");

         printf("\nDigite a nota do Exame Final: ");
         scanf("%f", &nota_prova);

         media_final = (media + nota_prova) / 2.0;

         printf("\nMedia Final: %.2f\n", media_final);

         if (media_final >= 7.0) {
             printf("Situacao: APROVADO\n");
             printf("Nota Final: 6\n");
         } 
		  else {
              printf("Situacao: REPROVADO\n");
              printf("Nota Final: %.2f\n", media_final);
         }
     }

     return 0;
}
    
 
