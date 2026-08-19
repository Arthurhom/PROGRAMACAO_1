#include <stdio.h>
#include <stdlib.h>


int main() {
	
	float produto1, produto2, produto3, produto4, valorcompra, valorcomprafinal;
	int percentual;
	
	printf("informe valor do produto1:\n");
	scanf("%f", &produto1);
	
	printf("informe valor do produto2:\n");
	scanf("%f", &produto2);
	
	printf("informe valor do produto3:\n");
	scanf("%f", &produto3);
	
	printf("informe valor do produto4:\n");
	scanf("%f", &produto4);
	
	valorcompra = produto1 + produto2 + produto3 + produto4;
	printf("\no valor sem desconto e:%.2f\n", valorcompra);
	
	if (valorcompra <= 100.00) {
		valorcomprafinal = valorcompra;
	    printf("\no valor total da sua compra e:%.2f\n", valorcomprafinal);
	}
	 else if (valorcompra > 100.00 && valorcompra <= 200.00) {
	 	 valorcomprafinal = (produto1 * 0.90) + produto2 + produto3 + produto4;
	     printf("\ndesconto de 10 porcento no primeiro produto!, o valor total da sua compra e:%.2f", valorcomprafinal);
	 }
	  else if (valorcompra > 200.00 && valorcompra <= 500.00) {
	  	  valorcomprafinal = (produto1 * 0.85) + (produto2 * 0.85) + produto3 + produto4;
	      printf("\ndesconto de 15 porcento nos dois primeiros produtos!, o valor total da sua compra e:%.2f", valorcomprafinal);
	  }
	   else {
        valorcomprafinal = valorcompra * 0.75;
        printf("\ndesconto de 25 na compra:%.2f", valorcomprafinal);
       }
	return 0;
}

