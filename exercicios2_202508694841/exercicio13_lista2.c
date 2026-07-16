#include <stdio.h>

int main() {
    int valor;
    
	printf("Digite um valor inteiro: ");
    scanf("%d", &valor) ;

    if (valor > 10) {
        printf("E MAIOR QUE 10!\n");
    } 
	 else {
        printf("NAO E MAIOR QUE 10!\n");
     }

    return 0;
}
