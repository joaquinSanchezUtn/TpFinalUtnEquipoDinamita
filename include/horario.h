#ifndef HORARIO_H
#define HORARIO_H

// Representa una hora del día con validación integrada.
typedef struct stHorario {
    int horas;
    int minutos;
    int esValido;
} Horario;

// Crea un Horario validando 0<=horas<=23 y 0<=minutos<=59.
// Retorna Horario con esValido=0 si los valores están fuera de rango.
Horario crear_horario(int horas, int minutos);

// Convierte un Horario a minutos totales desde medianoche.
int horario_a_minutos(Horario h);

// Imprime un Horario en formato HH:MM.
void imprimir_horario(Horario h);

// Imprime un Horario en formato HH:MM a un archivo.
void fimprimir_horario(Horario h, void *archivo);

#endif
