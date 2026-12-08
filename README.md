# SPE01
### Preguntas de reflexión - Reto temporizador

### 1. ¿En qué momento exacto del reto su proceso pasó del estado Running a Asleep?

Al inicio el proceso está en Running porque main va ejecutando sus instrucciones: revisa que se haya pasado el argumento, lo convierte con atoi, conecta la señal con signal(SIGALRM, manejador) y programa la primera alarma con alarm(1). El cambio a Asleep pasa justo cuando entra al while (1) y llama a pause(). En ese punto el proceso se queda esperando a que le llegue una señal y deja de usar la CPU. Lo pude comprobar con ps, donde el proceso aparecía con estado S (dormido).

Algo que me di cuenta es que esto no pasa solo una vez. Cada segundo llega SIGALRM, el proceso se despierta (vuelve a Running), ejecuta el manejador, que imprime "Faltan N segundos...", le resta uno a tiempo y vuelve a programar la alarma. Cuando termina el manejador, el while vuelve a llamar a pause() y el proceso se duerme otra vez. O sea, el temporizador funciona como un ciclo en el que el proceso se duerme, se despierta y se vuelve a dormir, hasta que llega a "BOOM" y se ejecuta exit(0).

### 2. ¿Qué ocurre si elimina la línea alarm(1) de dentro de la función manejadora? ¿Por qué sucede esto?

Si quito esa línea, el programa solo muestra "Faltan N segundos..." una vez y después se queda colgado. Nunca llega al "BOOM" y toca cerrarlo con Ctrl+C.

Esto pasa porque alarm() solo manda la señal una vez. No se repite automáticamente cada segundo. Entonces la única alarma que queda es la que se programa en main. Cuando esa llega, se ejecuta el manejador, se vuelve al while y se llama otra vez a pause(), pero ya no hay ninguna alarma pendiente que lo despierte. El programa termina igual que en el Paso 1, donde el proceso se quedaba dormido para siempre y el mensaje "Este mensaje nunca se mostrará" de verdad nunca salía.

En los Pasos 2 y 3 una sola alarma era suficiente porque el programa solo tenía que despertarse una vez. En el reto hay que despertar varias veces, así que el mismo manejador tiene que volver a programar la alarma para el siguiente segundo. Esa línea es la que hace que funcione la cuenta regresiva.

### 3. ¿Por qué cree que es necesario declarar la variable global como volatile?

Primero, la variable tiempo tiene que ser global porque al manejador no le puedo pasar los parámetros que yo quiera: solo recibe el número de la señal. Por eso el valor tiene que estar fuera de main para que el manejador también lo pueda usar.

El tema con volatile es que el manejador cambia tiempo en cualquier momento, cuando llega la señal, y no porque main lo haya llamado directamente. El compilador, al optimizar el código, podría pensar que la variable nunca cambia en main y guardarla en un registro en vez de leerla de memoria cada vez. Con volatile le digo al compilador que esa variable puede cambiar "desde afuera" y que siempre lea su valor real. Por ejemplo, si mi bucle fuera while (tiempo > 0) pause();, sin volatile el compilador podría asumir que tiempo no cambia y el bucle nunca terminaría.

Además usé sig_atomic_t en vez de int. Este tipo asegura que la variable se lea o se escriba de una sola vez, sin que una señal interrumpa a la mitad y deje un valor dañado. En resumen, volatile hace que el valor esté actualizado y sig_atomic_t hace que la operación sea segura con señales.

### 4. ¿Qué diferencia fundamental existe entre usar sleep() y usar alarm() + pause()?

Con sleep(n) el proceso simplemente se duerme n segundos y se queda bloqueado en esa misma línea. Programar la espera y esperar pasan al mismo tiempo, y mientras tanto el programa no puede hacer nada más.

Con alarm() + pause() esas dos cosas están separadas. alarm(1) solo le pide al sistema operativo que mande una señal en un segundo, pero el programa sigue avanzando. Luego pause() duerme el proceso hasta que llegue cualquier señal, no solo la de la alarma. Además, cuando llega la señal yo decido qué hacer usando un manejador, como pasó en el Paso 3 con la función despertador() y en mi reto con manejador().

En el temporizador también se podía hacer con un for y sleep(1). Pero con alarm() + pause() el programa reacciona a eventos (las señales), que es como trabaja el sistema operativo. También leí que en algunos sistemas sleep() usa por dentro la misma señal SIGALRM, entonces no es buena idea mezclar sleep() y alarm() en el mismo programa.

Lo que tienen en común es que ninguna de las dos gasta CPU mientras espera. Esto lo relaciono con la presentación que hice sobre comunicación entre procesos con pipe. Ahí veíamos que cuando un proceso hacía read() y el pipe estaba vacío, el proceso se quedaba dormido hasta que el otro proceso escribiera algo. No se quedaba preguntando todo el tiempo si ya había datos, solo esperaba a que el sistema lo despertara. También usábamos sleep() para que los procesos esperaran sin consumir CPU. Ahora veo que hay varias formas de dormir un proceso:

- Por tiempo, con sleep().
- Esperando datos, con read() en un pipe.
- Esperando una señal, con pause().

En todos los casos el proceso pasa a Asleep hasta que pasa lo que estaba esperando. Por eso mi while (1) no usa el 100% del CPU, a diferencia de un while (1) {} vacío, que se quedaría dando vueltas sin parar (espera activa).

### Conclusión

Con esta práctica entendí que un proceso no siempre está ejecutándose, sino que muchas veces está dormido esperando algo. En el Paso 1 vi que con solo pause() el proceso se queda dormido para siempre porque nadie lo despierta. En el Paso 2 aprendí que alarm() sirve para que el sistema operativo lo despierte después de un tiempo. En el Paso 3 vi que con un manejador puedo decidir qué hacer cuando llega la señal. El reto del temporizador juntó todo esto, y al hacerlo entendí por qué cada línea es importante. Sin el alarm(1) dentro del manejador la cuenta se queda congelada, sin la variable global el manejador no tendría con qué trabajar, y sin volatile sig_atomic_t el programa podría fallar dependiendo de cómo lo optimice el compilador.

Lo que más me gustó fue poder relacionarlo con lo que ya había visto en pipes. El read() bloqueante y el pause() siguen la misma idea: en vez de gastar CPU preguntando a cada rato, el proceso se duerme y el sistema operativo lo despierta cuando hace falta. Antes pensaba que el estado sleep solo significaba que el programa estaba quieto, pero ahora entiendo que es algo que ayuda a que varios procesos puedan compartir la CPU sin desperdiciarla. También aprendí que dentro de un manejador hay que tener cuidado con lo que se pone, porque funciones como printf() o exit() no se recomiendan ahí. En un programa más grande sería mejor que el manejador solo cambie la variable y que main se encargue de imprimir. Esto me deja claro que trabajar con señales es útil, pero hay que pensar bien en qué momento se ejecuta cada parte del código.
