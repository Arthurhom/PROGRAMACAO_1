#include <stdio.h>

int main() {
    char ascii;

    printf("Digite uma letra do alfabeto: ");
    scanf("%c", &ascii);

    if (ascii >= 'A' && ascii <= 'Z') {
        ascii = ascii + 32;
        printf("A minuscula dessa letra e: %c\n", ascii);
    }
    else if (ascii >= 'a' && ascii <= 'z') {
        ascii = ascii - 32;
        printf("A maiuscula dessa letra e: %c\n", ascii);
    }
    else {
        printf("Digite uma letra do alfabeto.\n");
    }

    return 0;
}