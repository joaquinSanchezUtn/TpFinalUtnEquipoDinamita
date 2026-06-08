#ifndef ESCENARIO_H
#define ESCENARIO_H

#include <stdio.h>
#include "pila.h"

// Representa un escenario del festival.
typedef struct stEscenario {
    int id;
    char nombre[50];
} Escenario;

// Crea un Escenario inválido (id=-1) para usar como centinela de error.
Escenario escenario_invalido(void);

// Retorna 1 si el escenario tiene id distinto de -1.
int escenario_es_valido(Escenario e);

// Agrega un escenario al arreglo dinámico. Retorna el nuevo tamaño o -1 si falló.
int escenario_alta(Escenario **escenarios, int cantidad, Escenario nuevo, Pila *historial);

// Modifica el escenario con el id dado. Retorna 1 si tuvo éxito, 0 si no encontró el id.
int escenario_modificar(Escenario *escenarios, int cantidad, int id, Escenario nuevo, Pila *historial);

// Elimina el escenario con el id dado compactando el arreglo. Retorna el nuevo tamaño o -1 si no encontró.
int escenario_baja(Escenario **escenarios, int cantidad, int id, Pila *historial);

// Busca recursivamente un escenario por id. Retorna un puntero al escenario o NULL.
Escenario *escenario_buscar_por_id(Escenario *escenarios, int cantidad, int id, int indice);

// Ordena el arreglo de escenarios por nombre usando bubble sort (modifica el arreglo original).
void escenario_ordenar_por_nombre(Escenario *escenarios, int cantidad);

// Imprime la lista de escenarios ordenados por nombre.
void escenario_listar(Escenario *escenarios, int cantidad);

// Exporta la lista de escenarios a un archivo de texto ya abierto.
void escenario_exportar(Escenario *escenarios, int cantidad, FILE *archivo);

// Genera un nuevo id único para escenarios basado en el máximo existente.
int escenario_generar_id(Escenario *escenarios, int cantidad);

#endif
