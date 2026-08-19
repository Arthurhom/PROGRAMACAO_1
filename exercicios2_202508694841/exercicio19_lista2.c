#include <stdio.h>

int main() {
    int horas1, horas2;
    float valor_hora1, valor_hora2;
    float salario1, salario2;

    printf("-Comparação de salario entre mestre e doutor (professor)-\n\n");

    printf("Horas-aula dadas e valor de hora dada ");
    scanf("%d %f", &horas1, &valor_hora1);

    printf("Horas-aula dadas e valor de hora dada ");
    scanf("%d %f", &horas2, &valor_hora2);

    salario1 = horas1 * valor_hora1;
    salario2 = horas2 * valor_hora2;

    printf("Salario Professor 1 (Mestre):  %.2f\n", salario1);
    printf("Salario Professor 2 (Doutor):  %.2f\n", salario2);

    if (salario1 > salario2) {
        printf("\nO Mestre tem o maior salario: %.2f\n", salario1);
    } 
	 else if (salario2 > salario1) {
         printf("\nO Doutor tem o maior salario: %.2f\n", salario2);
     } 
	  else {
        printf("\nAmbos os professores tem o mesmo salario: %.2f\n", salario1);
      }

    return 0;
}
    
 
