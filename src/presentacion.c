#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "presentacion.h"

#define MSG_MAX 150

Presentacion presentacion_invalida(void) {
    Presentacion p;
    p.id = -1;
    p.idArtista = -1;
    p.idEscenario = -1;
    p.inicio = crear_horario(0, 0);
    p.duracion = crear_duracion(1, 0);
    return p;
}

int presentacion_es_valida(Presentacion p) {
    return p.id != -1;
}

int presentacion_inicio_minutos(Presentacion p) {
    return horario_a_minutos(p.inicio);
}

int presentacion_fin_minutos(Presentacion p) {
    return horario_a_minutos(p.inicio) + duracion_a_minutos(p.duracion);
}

int presentacion_se_solapan(Presentacion a, Presentacion b) {
    int ini_a = presentacion_inicio_minutos(a);
    int fin_a = presentacion_fin_minutos(a);
    int ini_b = presentacion_inicio_minutos(b);
    int fin_b = presentacion_fin_minutos(b);
    return ini_a < fin_b && ini_b < fin_a;
}

int presentacion_escenario_disponible(Presentacion *presentaciones, int cantidad,
                                      Presentacion nueva, int id_excluir) {
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].id == id_excluir) continue;
        if (presentaciones[i].idEscenario != nueva.idEscenario) continue;
        if (presentacion_se_solapan(presentaciones[i], nueva)) return 0;
    }
    return 1;
}

int presentacion_artista_disponible(Presentacion *presentaciones, int cantidad,
                                    Presentacion nueva, int id_excluir) {
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].id == id_excluir) continue;
        if (presentaciones[i].idArtista != nueva.idArtista) continue;
        if (presentacion_se_solapan(presentaciones[i], nueva)) return 0;
    }
    return 1;
}

int presentacion_generar_id(Presentacion *presentaciones, int cantidad) {
    int max = 0;
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].id > max) max = presentaciones[i].id;
    }
    return max + 1;
}

static const char *nombre_artista(Artista *artistas, int cant, int id) {
    for (int i = 0; i < cant; i++) {
        if (artistas[i].id == id) return artistas[i].nombre;
    }
    return "(desconocido)";
}

static const char *nombre_escenario(Escenario *escenarios, int cant, int id) {
    for (int i = 0; i < cant; i++) {
        if (escenarios[i].id == id) return escenarios[i].nombre;
    }
    return "(desconocido)";
}

int presentacion_alta(Presentacion **presentaciones, int cantidad, Presentacion nueva,
                      Artista *artistas, int cant_artistas,
                      Escenario *escenarios, int cant_escenarios,
                      Pila *historial) {
    if (!presentacion_escenario_disponible(*presentaciones, cantidad, nueva, -1)) {
        printf("  Error: el escenario ya tiene una presentacion en ese horario.\n");
        return -1;
    }
    if (!presentacion_artista_disponible(*presentaciones, cantidad, nueva, -1)) {
        printf("  Error: el artista ya tiene una presentacion en ese horario.\n");
        return -1;
    }

    Presentacion *tmp = realloc(*presentaciones, (cantidad + 1) * sizeof(Presentacion));
    if (!tmp) return -1;
    *presentaciones = tmp;
    (*presentaciones)[cantidad] = nueva;

    char msg[MSG_MAX];
    snprintf(msg, MSG_MAX, "ALTA presentacion id=%d: %s en %s a las %02d:%02d",
             nueva.id,
             nombre_artista(artistas, cant_artistas, nueva.idArtista),
             nombre_escenario(escenarios, cant_escenarios, nueva.idEscenario),
             nueva.inicio.horas, nueva.inicio.minutos);
    pila_apilar(historial, msg, MSG_MAX);

    return cantidad + 1;
}

int presentacion_modificar(Presentacion **presentaciones, int cantidad, int id,
                           Presentacion nueva,
                           Artista *artistas, int cant_artistas,
                           Escenario *escenarios, int cant_escenarios,
                           Pila *historial) {
    int pos = -1;
    for (int i = 0; i < cantidad; i++) {
        if ((*presentaciones)[i].id == id) { pos = i; break; }
    }
    if (pos == -1) return 0;

    if (!presentacion_escenario_disponible(*presentaciones, cantidad, nueva, id)) {
        printf("  Error: el escenario ya tiene una presentacion en ese horario.\n");
        return 0;
    }
    if (!presentacion_artista_disponible(*presentaciones, cantidad, nueva, id)) {
        printf("  Error: el artista ya tiene una presentacion en ese horario.\n");
        return 0;
    }

    char msg[MSG_MAX];
    snprintf(msg, MSG_MAX, "MODIFICACION presentacion id=%d: horario %02d:%02d -> %02d:%02d",
             id,
             (*presentaciones)[pos].inicio.horas, (*presentaciones)[pos].inicio.minutos,
             nueva.inicio.horas, nueva.inicio.minutos);
    pila_apilar(historial, msg, MSG_MAX);

    (*presentaciones)[pos] = nueva;
    (*presentaciones)[pos].id = id;
    return 1;
}

int presentacion_baja(Presentacion **presentaciones, int cantidad, int id, Pila *historial) {
    int pos = -1;
    for (int i = 0; i < cantidad; i++) {
        if ((*presentaciones)[i].id == id) { pos = i; break; }
    }
    if (pos == -1) return -1;

    char msg[MSG_MAX];
    snprintf(msg, MSG_MAX, "BAJA presentacion id=%d (artista_id=%d, escenario_id=%d)",
             id, (*presentaciones)[pos].idArtista, (*presentaciones)[pos].idEscenario);
    pila_apilar(historial, msg, MSG_MAX);

    for (int i = pos; i < cantidad - 1; i++) {
        (*presentaciones)[i] = (*presentaciones)[i + 1];
    }

    int nuevo_cant = cantidad - 1;
    if (nuevo_cant == 0) {
        free(*presentaciones);
        *presentaciones = NULL;
    } else {
        Presentacion *tmp = realloc(*presentaciones, nuevo_cant * sizeof(Presentacion));
        if (tmp) *presentaciones = tmp;
    }
    return nuevo_cant;
}

Presentacion *presentacion_buscar_por_id(Presentacion *presentaciones, int cantidad,
                                          int id, int indice) {
    if (indice >= cantidad) return NULL;
    if (presentaciones[indice].id == id) return &presentaciones[indice];
    return presentacion_buscar_por_id(presentaciones, cantidad, id, indice + 1);
}

void presentacion_ordenar_por_inicio(Presentacion *presentaciones, int cantidad) {
    for (int i = 0; i < cantidad - 1; i++) {
        for (int j = 0; j < cantidad - i - 1; j++) {
            if (presentacion_inicio_minutos(presentaciones[j]) >
                presentacion_inicio_minutos(presentaciones[j + 1])) {
                Presentacion tmp = presentaciones[j];
                presentaciones[j] = presentaciones[j + 1];
                presentaciones[j + 1] = tmp;
            }
        }
    }
}

static void imprimir_cabecera_presentaciones(void) {
    printf("  %-4s %-30s %-30s %-8s %-10s\n",
           "ID", "Artista", "Escenario", "Inicio", "Duracion");
    printf("  %-4s %-30s %-30s %-8s %-10s\n",
           "---", "-------", "---------", "------", "--------");
}

static void imprimir_fila_presentacion(Presentacion p,
                                       Artista *artistas, int cant_a,
                                       Escenario *escenarios, int cant_e) {
    printf("  %-4d %-30s %-30s %02d:%02d    %dh %02dm\n",
           p.id,
           nombre_artista(artistas, cant_a, p.idArtista),
           nombre_escenario(escenarios, cant_e, p.idEscenario),
           p.inicio.horas, p.inicio.minutos,
           p.duracion.horas, p.duracion.minutos);
}

void presentacion_listar(Presentacion *presentaciones, int cantidad,
                         Artista *artistas, int cant_artistas,
                         Escenario *escenarios, int cant_escenarios) {
    if (cantidad == 0) {
        printf("  (sin presentaciones registradas)\n");
        return;
    }
    Presentacion *copia = malloc(cantidad * sizeof(Presentacion));
    if (!copia) return;
    memcpy(copia, presentaciones, cantidad * sizeof(Presentacion));
    presentacion_ordenar_por_inicio(copia, cantidad);
    imprimir_cabecera_presentaciones();
    for (int i = 0; i < cantidad; i++) {
        imprimir_fila_presentacion(copia[i], artistas, cant_artistas, escenarios, cant_escenarios);
    }
    free(copia);
}

void presentacion_listar_por_artista(Presentacion *presentaciones, int cantidad,
                                     int id_artista,
                                     Artista *artistas, int cant_artistas,
                                     Escenario *escenarios, int cant_escenarios) {
    int encontradas = 0;
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].idArtista == id_artista) encontradas++;
    }
    if (encontradas == 0) {
        printf("  (sin presentaciones para este artista)\n");
        return;
    }
    Presentacion *copia = malloc(encontradas * sizeof(Presentacion));
    if (!copia) return;
    int k = 0;
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].idArtista == id_artista) copia[k++] = presentaciones[i];
    }
    presentacion_ordenar_por_inicio(copia, encontradas);
    imprimir_cabecera_presentaciones();
    for (int i = 0; i < encontradas; i++) {
        imprimir_fila_presentacion(copia[i], artistas, cant_artistas, escenarios, cant_escenarios);
    }
    free(copia);
}

void presentacion_listar_por_escenario(Presentacion *presentaciones, int cantidad,
                                       int id_escenario,
                                       Artista *artistas, int cant_artistas,
                                       Escenario *escenarios, int cant_escenarios) {
    int encontradas = 0;
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].idEscenario == id_escenario) encontradas++;
    }
    if (encontradas == 0) {
        printf("  (sin presentaciones para este escenario)\n");
        return;
    }
    Presentacion *copia = malloc(encontradas * sizeof(Presentacion));
    if (!copia) return;
    int k = 0;
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].idEscenario == id_escenario) copia[k++] = presentaciones[i];
    }
    presentacion_ordenar_por_inicio(copia, encontradas);
    imprimir_cabecera_presentaciones();
    for (int i = 0; i < encontradas; i++) {
        imprimir_fila_presentacion(copia[i], artistas, cant_artistas, escenarios, cant_escenarios);
    }
    free(copia);
}

static void exportar_cabecera(FILE *f) {
    fprintf(f, "  %-4s %-30s %-30s %-8s %-10s\n",
            "ID", "Artista", "Escenario", "Inicio", "Duracion");
    fprintf(f, "  %-4s %-30s %-30s %-8s %-10s\n",
            "---", "-------", "---------", "------", "--------");
}

static void exportar_fila(Presentacion p, Artista *artistas, int cant_a,
                          Escenario *escenarios, int cant_e, FILE *f) {
    fprintf(f, "  %-4d %-30s %-30s %02d:%02d    %dh %02dm\n",
            p.id,
            nombre_artista(artistas, cant_a, p.idArtista),
            nombre_escenario(escenarios, cant_e, p.idEscenario),
            p.inicio.horas, p.inicio.minutos,
            p.duracion.horas, p.duracion.minutos);
}

void presentacion_exportar(Presentacion *presentaciones, int cantidad,
                           Artista *artistas, int cant_artistas,
                           Escenario *escenarios, int cant_escenarios,
                           FILE *archivo) {
    if (cantidad == 0) {
        fprintf(archivo, "  (sin presentaciones registradas)\n");
        return;
    }
    Presentacion *copia = malloc(cantidad * sizeof(Presentacion));
    if (!copia) return;
    memcpy(copia, presentaciones, cantidad * sizeof(Presentacion));
    presentacion_ordenar_por_inicio(copia, cantidad);
    exportar_cabecera(archivo);
    for (int i = 0; i < cantidad; i++) {
        exportar_fila(copia[i], artistas, cant_artistas, escenarios, cant_escenarios, archivo);
    }
    free(copia);
}

void presentacion_exportar_por_artista(Presentacion *presentaciones, int cantidad,
                                       int id_artista,
                                       Artista *artistas, int cant_artistas,
                                       Escenario *escenarios, int cant_escenarios,
                                       FILE *archivo) {
    int encontradas = 0;
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].idArtista == id_artista) encontradas++;
    }
    if (encontradas == 0) {
        fprintf(archivo, "  (sin presentaciones para este artista)\n");
        return;
    }
    Presentacion *copia = malloc(encontradas * sizeof(Presentacion));
    if (!copia) return;
    int k = 0;
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].idArtista == id_artista) copia[k++] = presentaciones[i];
    }
    presentacion_ordenar_por_inicio(copia, encontradas);
    exportar_cabecera(archivo);
    for (int i = 0; i < encontradas; i++) {
        exportar_fila(copia[i], artistas, cant_artistas, escenarios, cant_escenarios, archivo);
    }
    free(copia);
}

void presentacion_exportar_por_escenario(Presentacion *presentaciones, int cantidad,
                                         int id_escenario,
                                         Artista *artistas, int cant_artistas,
                                         Escenario *escenarios, int cant_escenarios,
                                         FILE *archivo) {
    int encontradas = 0;
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].idEscenario == id_escenario) encontradas++;
    }
    if (encontradas == 0) {
        fprintf(archivo, "  (sin presentaciones para este escenario)\n");
        return;
    }
    Presentacion *copia = malloc(encontradas * sizeof(Presentacion));
    if (!copia) return;
    int k = 0;
    for (int i = 0; i < cantidad; i++) {
        if (presentaciones[i].idEscenario == id_escenario) copia[k++] = presentaciones[i];
    }
    presentacion_ordenar_por_inicio(copia, encontradas);
    exportar_cabecera(archivo);
    for (int i = 0; i < encontradas; i++) {
        exportar_fila(copia[i], artistas, cant_artistas, escenarios, cant_escenarios, archivo);
    }
    free(copia);
}
