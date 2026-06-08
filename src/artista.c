#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "artista.h"

#ifdef _MSC_VER
#define strcasecmp _stricmp
#else
#include <strings.h>
#endif

#define MSG_MAX 100

Artista artista_invalido(void) {
    Artista a;
    a.id = -1;
    a.nombre[0] = '\0';
    a.genero[0] = '\0';
    return a;
}

int artista_es_valido(Artista a) {
    return a.id != -1;
}

int artista_generar_id(Artista *artistas, int cantidad) {
    int max = 0;
    for (int i = 0; i < cantidad; i++) {
        if (artistas[i].id > max) max = artistas[i].id;
    }
    return max + 1;
}

int artista_alta(Artista **artistas, int cantidad, Artista nuevo, Pila *historial) {
    Artista *tmp = realloc(*artistas, (cantidad + 1) * sizeof(Artista));
    if (!tmp) return -1;
    *artistas = tmp;
    (*artistas)[cantidad] = nuevo;

    char msg[MSG_MAX];
    snprintf(msg, MSG_MAX, "ALTA artista: %s (id=%d)", nuevo.nombre, nuevo.id);
    pila_apilar(historial, msg, MSG_MAX);

    return cantidad + 1;
}

int artista_modificar(Artista *artistas, int cantidad, int id, Artista nuevo, Pila *historial) {
    for (int i = 0; i < cantidad; i++) {
        if (artistas[i].id == id) {
            char msg[MSG_MAX];
            snprintf(msg, MSG_MAX, "MODIFICACION artista id=%d: '%s' -> '%s'",
                     id, artistas[i].nombre, nuevo.nombre);
            pila_apilar(historial, msg, MSG_MAX);

            artistas[i] = nuevo;
            artistas[i].id = id;
            return 1;
        }
    }
    return 0;
}

int artista_baja(Artista **artistas, int cantidad, int id, Pila *historial) {
    int pos = -1;
    for (int i = 0; i < cantidad; i++) {
        if ((*artistas)[i].id == id) {
            pos = i;
            break;
        }
    }
    if (pos == -1) return -1;

    char msg[MSG_MAX];
    snprintf(msg, MSG_MAX, "BAJA artista: %s (id=%d)", (*artistas)[pos].nombre, id);
    pila_apilar(historial, msg, MSG_MAX);

    for (int i = pos; i < cantidad - 1; i++) {
        (*artistas)[i] = (*artistas)[i + 1];
    }

    int nuevo_cant = cantidad - 1;
    if (nuevo_cant == 0) {
        free(*artistas);
        *artistas = NULL;
    } else {
        Artista *tmp = realloc(*artistas, nuevo_cant * sizeof(Artista));
        if (tmp) *artistas = tmp;
    }
    return nuevo_cant;
}

Artista *artista_buscar_por_id(Artista *artistas, int cantidad, int id, int indice) {
    if (indice >= cantidad) return NULL;
    if (artistas[indice].id == id) return &artistas[indice];
    return artista_buscar_por_id(artistas, cantidad, id, indice + 1);
}

int artista_buscar_por_nombre(Artista *artistas, int cantidad, const char *nombre) {
    for (int i = 0; i < cantidad; i++) {
        if (strcasecmp(artistas[i].nombre, nombre) == 0) return i;
    }
    return -1;
}

void artista_ordenar_por_nombre(Artista *artistas, int cantidad) {
    for (int i = 0; i < cantidad - 1; i++) {
        for (int j = 0; j < cantidad - i - 1; j++) {
            if (strcasecmp(artistas[j].nombre, artistas[j + 1].nombre) > 0) {
                Artista tmp = artistas[j];
                artistas[j] = artistas[j + 1];
                artistas[j + 1] = tmp;
            }
        }
    }
}

void artista_listar(Artista *artistas, int cantidad) {
    if (cantidad == 0) {
        printf("  (sin artistas registrados)\n");
        return;
    }
    Artista *copia = malloc(cantidad * sizeof(Artista));
    if (!copia) return;
    memcpy(copia, artistas, cantidad * sizeof(Artista));
    artista_ordenar_por_nombre(copia, cantidad);

    printf("  %-5s %-50s %-30s\n", "ID", "Nombre", "Genero");
    printf("  %-5s %-50s %-30s\n", "---", "------", "------");
    for (int i = 0; i < cantidad; i++) {
        printf("  %-5d %-50s %-30s\n", copia[i].id, copia[i].nombre, copia[i].genero);
    }
    free(copia);
}

void artista_exportar(Artista *artistas, int cantidad, FILE *archivo) {
    if (cantidad == 0) {
        fprintf(archivo, "  (sin artistas registrados)\n");
        return;
    }
    Artista *copia = malloc(cantidad * sizeof(Artista));
    if (!copia) return;
    memcpy(copia, artistas, cantidad * sizeof(Artista));
    artista_ordenar_por_nombre(copia, cantidad);

    fprintf(archivo, "  %-5s %-50s %-30s\n", "ID", "Nombre", "Genero");
    fprintf(archivo, "  %-5s %-50s %-30s\n", "---", "------", "------");
    for (int i = 0; i < cantidad; i++) {
        fprintf(archivo, "  %-5d %-50s %-30s\n", copia[i].id, copia[i].nombre, copia[i].genero);
    }
    free(copia);
}
