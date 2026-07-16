 #include <stdio.h>

  void main() {
  	  double total_s;
      int horas, minutos, segundos;

      printf("Digite o tempo em segundos: ");
      scanf("%lf", &total_s);

      horas = total_s / 3600;
      minutos = (int)(total_s / 60 ) % 60;
      segundos = (int)total_s % 60;

      printf("%.2d horas %.2d minutos %.2d segundos \n", horas, minutos, segundos);

    
}

	
