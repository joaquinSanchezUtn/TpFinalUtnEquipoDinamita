#ifndef ARTISTA_H
#define ARTISTA_H

#include <stdio.h>
#include "pila.h"

// Representa un artista del festival.
typedef struct stArtista {
    int id;
    char nombre[50];
    char genero[30];
} Artista;

// Crea un Artista inválido (id=-1) para usar como centinela de error.
Artista artista_invalido(void);

// Retorna 1 si el artista tiene id distinto de -1.
int artista_es_valido(Artista a);

// Agrega un artista al arreglo dinámico. Retorna el nuevo tamaño o -1 si falló.
int artista_alta(Artista **artistas, int cantidad, Artista nuevo, Pila *historial);

// Modifica el artista con el id dado. Retorna 1 si tuvo éxito, 0 si no encontró el id.
int artista_modificar(Artista *artistas, int cantidad, int id, Artista nuevo, Pila *historial);

// Elimina el artista con el id dado compactando el arreglo. Retorna el nuevo tamaño o -1 si no encontró.
int artista_baja(Artista **artistas, int cantidad, int id, Pila *historial);

// Busca recursivamente un artista por id. Retorna un puntero al artista o NULL.
Artista *artista_buscar_por_id(Artista *artistas, int cantidad, int id, int indice);

// Busca un artista por nombre exacto (sin distinción de mayúsculas). Retorna índice o -1.
int artista_buscar_por_nombre(Artista *artistas, int cantidad, const char *nombre);

// Ordena el arreglo de artistas por nombre usando bubble sort (modifica el arreglo original).
void artista_ordenar_por_nombre(Artista *artistas, int cantidad);

// Imprime la lista de artistas ordenados por nombre.
void artista_listar(Artista *artistas, int cantidad);

// Exporta la lista de artistas a un archivo de texto ya abierto.
void artista_exportar(Artista *artistas, int cantidad, FILE *archivo);

// Genera un nuevo id único para artistas basado en el máximo existente.
int artista_generar_id(Artista *artistas, int cantidad);

#endif
