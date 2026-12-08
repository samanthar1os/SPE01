//Paso 2: alarma con alarm() y SIGALRM
#include <stdio.h>
#include <unistd.h>
 
int main() {
    printf("1. Entrando en estado Dormido por 3 segundos...\n");
    alarm(3); // El sistema enviará SIGALRM en 3 segundos
    pause();  // El proceso se duerme
 
    printf("2. Desperté. El pause() ha terminado.\n");
    return 0;
}
