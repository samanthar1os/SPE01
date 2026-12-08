//Reto: temporizador

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
 
/* Variable global: el manejador no recibe parametros propios,
   asi que el tiempo debe vivir fuera de main. */
volatile sig_atomic_t tiempo;
 
/* Se ejecuta cada vez que llega SIGALRM */
void manejador(int s) {
    (void)s; /* no usamos el numero de senal; evita advertencia con -Wall */
 
    if (tiempo > 0) {
        printf("Faltan %d segundos...\n", (int)tiempo);
        tiempo--;
        alarm(1); /* se vuelve a programar la alarma para el siguiente segundo */
    } else {
        printf("BOOM\n");
        exit(0);
    }
}
 
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s <segundos>\n", argv[0]);
        return 1;
    }
 
    tiempo = atoi(argv[1]);
    if (tiempo <= 0) {
        printf("Ingrese un numero entero mayor que 0.\n");
        return 1;
    }
 
    signal(SIGALRM, manejador); /* conectamos SIGALRM con nuestra funcion */
    alarm(1);                   /* primera alarma en 1 segundo */
 
    while (1) {
        pause(); /* el proceso duerme hasta que llegue una senal */
    }
 
    return 0;
}
