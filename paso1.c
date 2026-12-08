//SPE01 - Paso 1: proceso dormido con pause()
#include <stdio.h>

#include <unistd.h>

int main() {
printf("1. Entrando en estado Dormido (Asleep) ... \n");
pause(); // El proceso se suspende indefinidamente
printf("Este mensaje nunca se mostrará.\n");
return 0;
