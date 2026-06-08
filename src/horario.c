#include <stdio.h>
#include "horario.h"

Horario crear_horario(int horas, int minutos) {
    Horario h;
    if (horas < 0 || horas > 23 || minutos < 0 || minutos > 59) {
        h.horas = 0;
        h.minutos = 0;
        h.esValido = 0;
    } else {
        h.horas = horas;
        h.minutos = minutos;
        h.esValido = 1;
    }
    return h;
}

int horario_a_minutos(Horario h) {
    return h.horas * 60 + h.minutos;
}

void imprimir_horario(Horario h) {
    printf("%02d:%02d", h.horas, h.minutos);
}

void fimprimir_horario(Horario h, void *archivo) {
    fprintf((FILE *)archivo, "%02d:%02d", h.horas, h.minutos);
}
