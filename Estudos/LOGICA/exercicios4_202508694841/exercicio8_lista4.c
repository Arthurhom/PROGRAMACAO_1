#include <stdio.h>
#include <string.h>

void main() {
    char usuario[20], senha[20];
    char usuario_correto[] = "Bolsinha@mail.com";
    char senha_correta[]   = "*132Bibi";
    int logado = 0;

    for (int i = 0; i <= 2; i++) {

        printf("digite seu login: ");
        scanf("%s", usuario);

        printf("digite sua senha: ");
        scanf("%s", senha);

        if (strcmp(usuario, usuario_correto) == 0 && strcmp(senha, senha_correta) == 0) { /* compara duas strings a digitada e a correta a funcao strcmp retorna 0 
		se ambas as comparaçoes forem iguais */
            logado = 1;
            break;
        } 
		 else {
             printf("usuario ou senha incorretos!\n");
             if (i < 3) {
                 printf("tentativas restantes: %d\n", 3 - i);
            }
         }
    }

    if (logado) {
        printf("\nBem-vindo, %s! \n", usuario);
    } 
	 else {
         printf("\nConta bloqueada! Numero de tentativas esgotado.\n");
     }
}
