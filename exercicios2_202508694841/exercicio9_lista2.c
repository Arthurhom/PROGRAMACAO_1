#include <stdio.h>
#include <math.h>

int main() {
    double x;
    int letra;

    printf("\nDigite o valor de x: ");
    scanf("%lf", &x);

    printf("\n qual numero (de 1 a 6)?:\n");
    printf("1 - a) y = x^3 + 5x^7 + 2x^9\n");
    printf("2 - b) y = sen(x) / x\n");
    printf("3 - c) y = (1 + 1/x)^x\n");
    printf("4 - d) y = sqrt(ln(|x|+1)) + log2(|x|+1)\n");
    printf("5 - e) y = sen^-1(x) + cos^-1(x)\n");
    printf("6 - todas s\n");
    printf("\nNumero(de 1 a 6): ");
    scanf("%d", &letra);

    printf("\n");

    switch (letra) {
        case 1:
            printf("a) y = x^3 + 5x^7 + 2x^9 = %.6lf\n",
                pow(x, 3) + 5*pow(x, 7) + 2*pow(x, 9));
            break;

        case 2:
            if (x != 0)
                printf("b) y = %.2lf\n", sin(x) / x);
            else
                printf("b) y = indefinida para x = 0\n");
            break;

        case 3:
            if (x != 0)
                printf("c) y = %.2lf\n", pow(1.0 + 1.0/x, x));
            else
                printf("c) y = indefinido para x = 0\n");
            break;

        case 4:
            printf("d) y = %.2lf\n",
                sqrt(log(fabs(x) + 1)) + log2(fabs(x) + 1));
            break;

        case 5:
            if (x >= -1 && x <= 1)
                printf("e) y = %.2lf\n", asin(x) + acos(x));
            else
                printf("e) y indefinido para modulo de x > 1\n");
            break;

        case 6:
            printf("a) y = %.2lf\n",
                pow(x, 3) + 5*pow(x, 7) + 2*pow(x, 9));

            if (x != 0)
                printf("b) y = %.2lf\n", sin(x) / x);
            else
                printf("b) y = indefinido para x = 0\n");

            if (x != 0)
                printf("c) y = %.2lf\n", pow(1.0 + 1.0/x, x));
            else
                printf("c) y = indefinido para x = 0\n");

            printf("d) y = %.2f\n",
                sqrt(log(fabs(x) + 1)) + log2(fabs(x) + 1));

            if (x >= -1 && x <= 1)
                printf("e) y = %.2lf\n", asin(x) + acos(x));
            else
                printf("e) y = indefinido para modulo de x > 1\n");
            break;

        default:
            printf("caso invalido!\n");
    }

    return 0;
}
