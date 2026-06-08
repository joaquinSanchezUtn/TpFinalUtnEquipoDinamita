#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "escenario.h"

#ifdef _MSC_VER
#define strcasecmp _stricmp
#else
#include <strings.h>
#endif

#define MSG_MAX 100

Escenario escenario_invalido(void) {
    Escenario e;
    e.id = -1;
    e.nombre[0] = '\0';
    return e;
}

int escenario_es_valido(Escenario e) {
    return e.id != -1;
}

int escenario_generar_id(Escenario *escenarios, int cantidad) {
    int max = 0;
    for (int i = 0; i < cantidad; i++) {
        if (escenarios[i].id > max) max = escenarios[i].id;
    }
    return max + 1;
}

int escenario_alta(Escenario **escenarios, int cantidad, Escenario nuevo, Pila *historial) {
    Escenario *tmp = realloc(*escenarios, (cantidad + 1) * sizeof(Escenario));
    if (!tmp) return -1;
    *escenarios = tmp;
    (*escenarios)[cantidad] = nuevo;

    char msg[MSG_MAX];
    snprintf(msg, MSG_MAX, "ALTA escenario: %s (id=%d)", nuevo.nombre, nuevo.id);
    pila_apilar(historial, msg, MSG_MAX);

    return cantidad + 1;
}

int escenario_modificar(Escenario *escenarios, int cantidad, int id, Escenario nuevo, Pila *historial) {
    for (int i = 0; i < cantidad; i++) {
        if (escenarios[i].id == id) {
            char msg[MSG_MAX];
            snprintf(msg, MSG_MAX, "MODIFICACION escenario id=%d: '%s' -> '%s'",
                     id, escenarios[i].nombre, nuevo.nombre);
            pila_apilar(historial, msg, MSG_MAX);

            escenarios[i] = nuevo;
            escenarios[i].id = id;
            return 1;
        }
    }
    return 0;
}

int escenario_baja(Escenario **escenarios, int cantidad, int id, Pila *historial) {
    int pos = -1;
    for (int i = 0; i < cantidad; i++) {
        if ((*escenarios)[i].id == id) {
            pos = i;
            break;
        }
    }
    if (pos == -1) return -1;

    char msg[MSG_MAX];
    snprintf(msg, MSG_MAX, "BAJA escenario: %s (id=%d)", (*escenarios)[pos].nombre, id);
    pila_apilar(historial, msg, MSG_MAX);

    for (int i = pos; i < cantidad - 1; i++) {
        (*escenarios)[i] = (*escenarios)[i + 1];
    }

    int nuevo_cant = cantidad - 1;
    if (nuevo_cant == 0) {
        free(*escenarios);
        *escenarios = NULL;
    } else {
        Escenario *tmp = realloc(*escenarios, nuevo_cant * sizeof(Escenario));
        if (tmp) *escenarios = tmp;
    }
    return nuevo_cant;
}

Escenario *escenario_buscar_por_id(Escenario *escenarios, int cantidad, int id, int indice) {
    if (indice >= cantidad) return NULL;
    if (escenarios[indice].id == id) return &escenarios[indice];
    return escenario_buscar_por_id(escenarios, cantidad, id, indice + 1);
}

void escenario_ordenar_por_nombre(Escenario *escenarios, int cantidad) {
    for (int i = 0; i < cantidad - 1; i++) {
        for (int j = 0; j < cantidad - i - 1; j++) {
            if (strcasecmp(escenarios[j].nombre, escenarios[j + 1].nombre) > 0) {
                Escenario tmp = escenarios[j];
                escenarios[j] = escenarios[j + 1];
                escenarios[j + 1] = tmp;
            }
        }
    }
}

void escenario_listar(Escenario *escenarios, int cantidad) {
    if (cantidad == 0) {
        printf("  (sin escenarios registrados)\n");
        return;
    }
    Escenario *copia = malloc(cantidad * sizeof(Escenario));
    if (!copia) return;
    memcpy(copia, escenarios, cantidad * sizeof(Escenario));
    escenario_ordenar_por_nombre(copia, cantidad);

    printf("  %-5s %-50s\n", "ID", "Nombre");
    printf("  %-5s %-50s\n", "---", "------");
    for (int i = 0; i < cantidad; i++) {
        printf("  %-5d %-50s\n", copia[i].id, copia[i].nombre);
    }
    free(copia);
}

void escenario_exportar(Escenario *escenarios, int cantidad, FILE *archivo) {
    if (cantidad == 0) {
        fprintf(archivo, "  (sin escenarios registrados)\n");
        return;
    }
    Escenario *copia = malloc(cantidad * sizeof(Escenario));
    if (!copia) return;
    memcpy(copia, escenarios, cantidad * sizeof(Escenario));
    escenario_ordenar_por_nombre(copia, cantidad);

    fprintf(archivo, "  %-5s %-50s\n", "ID", "Nombre");
    fprintf(archivo, "  %-5s %-50s\n", "---", "------");
    for (int i = 0; i < cantidad; i++) {
        fprintf(archivo, "  %-5d %-50s\n", copia[i].id, copia[i].nombre);
    }
    free(copia);
}
