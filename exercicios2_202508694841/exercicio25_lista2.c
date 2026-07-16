#include <stdio.h>
#include <string.h>

int main() {
    char time1[20], time2[20];
    int gols1, gols2;

    printf("Nome do Time 1: ");
    scanf("%s", time1);
    printf("Gols do Time 1: ");
    scanf("%d", &gols1);

    printf("Nome do Time 2: ");
    scanf("%s", time2);
    printf("Gols do Time 2: ");
    scanf("%d", &gols2);

    if (gols1 > gols2) {
        printf("Vencedor da partida foi: ", time1);
        printf("\nPLACAR - %s : %d X %d : %s", time1, gols1, gols2, time2);
    }
    else if (gols2 > gols1) {

        printf("Vencedor da partida foi: ", time2);
        printf("\nPLACAR - %s : %d X %d : %s", time2, gols2, gols1, time1);
     }
    else {
        printf("empatou");
        printf("\nPLACAR - %s : %d X %d : %s", time2, gols2, time2, time1);
      }
    return 0;
}
