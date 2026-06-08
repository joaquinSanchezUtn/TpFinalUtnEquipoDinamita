#ifndef DURACION_H
#define DURACION_H

// Representa una duración de tiempo con validación integrada.
// A diferencia de Horario, horas puede superar 23.
typedef struct stDuracion {
    int horas;
    int minutos;
    int esValido;
} Duracion;

// Crea una Duracion validando horas>=0, 0<=minutos<=59 y duración total>0.
// Retorna Duracion con esValido=0 si los valores son inválidos.
Duracion crear_duracion(int horas, int minutos);

// Convierte una Duracion a minutos totales.
int duracion_a_minutos(Duracion d);

// Imprime una Duracion en formato HHh MMm.
void imprimir_duracion(Duracion d);

// Imprime una Duracion en formato HHh MMm a un archivo.
void fimprimir_duracion(Duracion d, void *archivo);

#endif
