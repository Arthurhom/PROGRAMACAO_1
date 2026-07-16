#include <stdio.h>

  int main() {
      int anos, meses, dias;

      printf("Digite sua idade em anos: ");
      scanf("%d", &anos);

      meses = anos * 12;
      printf("sua idade em meses e:%d\n ", meses);
      
      dias = anos * 365;
      printf("sua idade em dias e:%d\n ", dias);

      return 0;
  }
