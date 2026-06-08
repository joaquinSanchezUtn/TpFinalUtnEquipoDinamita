#include <stdio.h>
#include "duracion.h"

Duracion crear_duracion(int horas, int minutos) {
    Duracion d;
    if (horas < 0 || minutos < 0 || minutos > 59 || (horas == 0 && minutos == 0)) {
        d.horas = 0;
        d.minutos = 0;
        d.esValido = 0;
    } else {
        d.horas = horas;
        d.minutos = minutos;
        d.esValido = 1;
    }
    return d;
}

int duracion_a_minutos(Duracion d) {
    return d.horas * 60 + d.minutos;
}

void imprimir_duracion(Duracion d) {
    printf("%dh %02dm", d.horas, d.minutos);
}

void fimprimir_duracion(Duracion d, void *archivo) {
    fprintf((FILE *)archivo, "%dh %02dm", d.horas, d.minutos);
}
