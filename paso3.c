//Paso 3: captura de la señal con un manejador

#include <stdio.h>
#include <signal.h>
#include <unistd.h>
 
// Se ejecuta automáticamente cuando llega la alarma
void despertador(int num_senal) {
    printf("RIIING. Señal recibida: %d\n", num_senal);
}
 
int main() {
    signal(SIGALRM, despertador); // Conectamos la alarma a la función
    printf("1. Entrando en estado Dormido...\n");
    alarm(3);
    pause();
 
    printf("2. El pause() ha terminado. Saliendo del programa.\n");
    return 0;
}
