#include <stdio.h>

int main() {

 int n = 0;
 int nf = 1;

printf("entre com um numero: ");
scanf("%d", &n);

for (int i = 1; i <= n; i++) {
	
	nf = nf * i;
}

printf("o numero fatorial e: %d ", nf);

return 0;	
	
}
