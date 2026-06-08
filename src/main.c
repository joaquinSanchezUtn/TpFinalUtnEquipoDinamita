#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include "artista.h"
#include "escenario.h"
#include "presentacion.h"
#include "pila.h"

#define DAT_ARTISTAS     "data/artistas.dat"
#define DAT_ESCENARIOS   "data/escenarios.dat"
#define DAT_PRESENTACIONES "data/presentaciones.dat"

typedef struct stEstado {
    Artista      *artistas;
    int           cant_artistas;
    Escenario    *escenarios;
    int           cant_escenarios;
    Presentacion *presentaciones;
    int           cant_presentaciones;
    Pila          historial;
} Estado;

static void limpiar_pantalla(void) {
    printf("\n");
}

static void pausar(void) {
    printf("\n  Presione Enter para continuar...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void leer_linea(char *buf, int max) {
    if (!fgets(buf, max, stdin)) buf[0] = '\0';
    buf[strcspn(buf, "\n")] = '\0';
}

static int leer_entero(void) {
    char buf[32];
    leer_linea(buf, sizeof(buf));
    return atoi(buf);
}

/* ── Persistencia ── */

static void guardar_artistas(Estado *e) {
    FILE *f = fopen(DAT_ARTISTAS, "wb");
    if (!f) return;
    fwrite(&e->cant_artistas, sizeof(int), 1, f);
    if (e->cant_artistas > 0)
        fwrite(e->artistas, sizeof(Artista), e->cant_artistas, f);
    fclose(f);
}

static void guardar_escenarios(Estado *e) {
    FILE *f = fopen(DAT_ESCENARIOS, "wb");
    if (!f) return;
    fwrite(&e->cant_escenarios, sizeof(int), 1, f);
    if (e->cant_escenarios > 0)
        fwrite(e->escenarios, sizeof(Escenario), e->cant_escenarios, f);
    fclose(f);
}

static void guardar_presentaciones(Estado *e) {
    FILE *f = fopen(DAT_PRESENTACIONES, "wb");
    if (!f) return;
    fwrite(&e->cant_presentaciones, sizeof(int), 1, f);
    if (e->cant_presentaciones > 0)
        fwrite(e->presentaciones, sizeof(Presentacion), e->cant_presentaciones, f);
    fclose(f);
}

static void guardar_todo(Estado *e) {
    guardar_artistas(e);
    guardar_escenarios(e);
    guardar_presentaciones(e);
}

static void cargar_artistas(Estado *e) {
    FILE *f = fopen(DAT_ARTISTAS, "rb");
    if (!f) return;
    fread(&e->cant_artistas, sizeof(int), 1, f);
    if (e->cant_artistas > 0) {
        e->artistas = malloc(e->cant_artistas * sizeof(Artista));
        if (e->artistas)
            fread(e->artistas, sizeof(Artista), e->cant_artistas, f);
        else
            e->cant_artistas = 0;
    }
    fclose(f);
}

static void cargar_escenarios(Estado *e) {
    FILE *f = fopen(DAT_ESCENARIOS, "rb");
    if (!f) return;
    fread(&e->cant_escenarios, sizeof(int), 1, f);
    if (e->cant_escenarios > 0) {
        e->escenarios = malloc(e->cant_escenarios * sizeof(Escenario));
        if (e->escenarios)
            fread(e->escenarios, sizeof(Escenario), e->cant_escenarios, f);
        else
            e->cant_escenarios = 0;
    }
    fclose(f);
}

static void cargar_presentaciones(Estado *e) {
    FILE *f = fopen(DAT_PRESENTACIONES, "rb");
    if (!f) return;
    fread(&e->cant_presentaciones, sizeof(int), 1, f);
    if (e->cant_presentaciones > 0) {
        e->presentaciones = malloc(e->cant_presentaciones * sizeof(Presentacion));
        if (e->presentaciones)
            fread(e->presentaciones, sizeof(Presentacion), e->cant_presentaciones, f);
        else
            e->cant_presentaciones = 0;
    }
    fclose(f);
}

/* ── Historial ── */

static void imprimir_operacion(void *dato) {
    printf("  - %s\n", (char *)dato);
}

static void menu_historial(Estado *e) {
    limpiar_pantalla();
    printf("=== HISTORIAL DE OPERACIONES ===\n");
    if (pila_esta_vacia(&e->historial)) {
        printf("  (sin operaciones registradas)\n");
    } else {
        printf("  (mas reciente primero)\n\n");
        pila_imprimir_recursivo(e->historial.tope, imprimir_operacion);
    }
    pausar();
}

/* ── Exportar ── */

static void exportar_listado(Estado *e) {
    limpiar_pantalla();
    printf("=== EXPORTAR LISTADO ===\n\n");
    printf("  1. Artistas\n");
    printf("  2. Escenarios\n");
    printf("  3. Presentaciones (todas)\n");
    printf("  4. Presentaciones por artista\n");
    printf("  5. Presentaciones por escenario\n");
    printf("  0. Volver\n\n");
    printf("  Opcion: ");
    int op = leer_entero();
    if (op == 0) return;

    char nombre_archivo[100];
    printf("  Nombre del archivo (sin extension): ");
    leer_linea(nombre_archivo, sizeof(nombre_archivo));
    if (nombre_archivo[0] == '\0') {
        printf("  Nombre invalido.\n");
        pausar();
        return;
    }
    char ruta[120];
    snprintf(ruta, sizeof(ruta), "%s.txt", nombre_archivo);

    FILE *f = fopen(ruta, "w");
    if (!f) {
        printf("  Error al crear el archivo.\n");
        pausar();
        return;
    }

    time_t ahora = time(NULL);
    char fecha_buf[64];
    strftime(fecha_buf, sizeof(fecha_buf), "%Y-%m-%d %H:%M:%S", localtime(&ahora));
    fprintf(f, "Exportado: %s\n\n", fecha_buf);

    switch (op) {
        case 1:
            fprintf(f, "=== LISTADO DE ARTISTAS ===\n\n");
            artista_exportar(e->artistas, e->cant_artistas, f);
            break;
        case 2:
            fprintf(f, "=== LISTADO DE ESCENARIOS ===\n\n");
            escenario_exportar(e->escenarios, e->cant_escenarios, f);
            break;
        case 3:
            fprintf(f, "=== LISTADO DE PRESENTACIONES ===\n\n");
            presentacion_exportar(e->presentaciones, e->cant_presentaciones,
                                  e->artistas, e->cant_artistas,
                                  e->escenarios, e->cant_escenarios, f);
            break;
        case 4: {
            printf("  ID del artista: ");
            int id = leer_entero();
            Artista *a = artista_buscar_por_id(e->artistas, e->cant_artistas, id, 0);
            if (!a) { printf("  Artista no encontrado.\n"); fclose(f); pausar(); return; }
            fprintf(f, "=== PRESENTACIONES DE %s ===\n\n", a->nombre);
            presentacion_exportar_por_artista(e->presentaciones, e->cant_presentaciones,
                                              id, e->artistas, e->cant_artistas,
                                              e->escenarios, e->cant_escenarios, f);
            break;
        }
        case 5: {
            printf("  ID del escenario: ");
            int id = leer_entero();
            Escenario *esc = escenario_buscar_por_id(e->escenarios, e->cant_escenarios, id, 0);
            if (!esc) { printf("  Escenario no encontrado.\n"); fclose(f); pausar(); return; }
            fprintf(f, "=== PRESENTACIONES EN %s ===\n\n", esc->nombre);
            presentacion_exportar_por_escenario(e->presentaciones, e->cant_presentaciones,
                                                id, e->artistas, e->cant_artistas,
                                                e->escenarios, e->cant_escenarios, f);
            break;
        }
        default:
            printf("  Opcion invalida.\n");
            fclose(f);
            pausar();
            return;
    }

    fclose(f);
    printf("  Exportado correctamente a '%s'.\n", ruta);
    pausar();
}

/* ── Menú Artistas ── */

static void menu_artistas(Estado *e) {
    int salir = 0;
    while (!salir) {
        limpiar_pantalla();
        printf("=== GESTION DE ARTISTAS ===\n\n");
        printf("  1. Alta\n");
        printf("  2. Modificacion\n");
        printf("  3. Baja\n");
        printf("  4. Listar\n");
        printf("  0. Volver\n\n");
        printf("  Opcion: ");
        int op = leer_entero();

        switch (op) {
            case 1: {
                Artista nuevo;
                printf("  Nombre: ");
                leer_linea(nuevo.nombre, sizeof(nuevo.nombre));
                printf("  Genero musical: ");
                leer_linea(nuevo.genero, sizeof(nuevo.genero));
                if (nuevo.nombre[0] == '\0') {
                    printf("  Nombre invalido.\n");
                    pausar();
                    break;
                }
                nuevo.id = artista_generar_id(e->artistas, e->cant_artistas);
                int nuevo_cant = artista_alta(&e->artistas, e->cant_artistas, nuevo, &e->historial);
                if (nuevo_cant == -1) {
                    printf("  Error al agregar artista.\n");
                } else {
                    e->cant_artistas = nuevo_cant;
                    guardar_artistas(e);
                    printf("  Artista agregado con id=%d.\n", nuevo.id);
                }
                pausar();
                break;
            }
            case 2: {
                artista_listar(e->artistas, e->cant_artistas);
                printf("  ID a modificar: ");
                int id = leer_entero();
                Artista *encontrado = artista_buscar_por_id(e->artistas, e->cant_artistas, id, 0);
                if (!encontrado) {
                    printf("  Artista no encontrado.\n");
                    pausar();
                    break;
                }
                Artista nuevo = *encontrado;
                printf("  Nuevo nombre (actual: %s): ", encontrado->nombre);
                leer_linea(nuevo.nombre, sizeof(nuevo.nombre));
                printf("  Nuevo genero (actual: %s): ", encontrado->genero);
                leer_linea(nuevo.genero, sizeof(nuevo.genero));
                if (artista_modificar(e->artistas, e->cant_artistas, id, nuevo, &e->historial)) {
                    guardar_artistas(e);
                    printf("  Artista modificado.\n");
                } else {
                    printf("  Error al modificar.\n");
                }
                pausar();
                break;
            }
            case 3: {
                artista_listar(e->artistas, e->cant_artistas);
                printf("  ID a eliminar: ");
                int id = leer_entero();
                int nuevo_cant = artista_baja(&e->artistas, e->cant_artistas, id, &e->historial);
                if (nuevo_cant == -1) {
                    printf("  Artista no encontrado.\n");
                } else {
                    e->cant_artistas = nuevo_cant;
                    guardar_artistas(e);
                    printf("  Artista eliminado.\n");
                }
                pausar();
                break;
            }
            case 4:
                artista_listar(e->artistas, e->cant_artistas);
                pausar();
                break;
            case 0:
                salir = 1;
                break;
            default:
                printf("  Opcion invalida.\n");
                pausar();
        }
    }
}

/* ── Menú Escenarios ── */

static void menu_escenarios(Estado *e) {
    int salir = 0;
    while (!salir) {
        limpiar_pantalla();
        printf("=== GESTION DE ESCENARIOS ===\n\n");
        printf("  1. Alta\n");
        printf("  2. Modificacion\n");
        printf("  3. Baja\n");
        printf("  4. Listar\n");
        printf("  0. Volver\n\n");
        printf("  Opcion: ");
        int op = leer_entero();

        switch (op) {
            case 1: {
                Escenario nuevo;
                printf("  Nombre: ");
                leer_linea(nuevo.nombre, sizeof(nuevo.nombre));
                if (nuevo.nombre[0] == '\0') {
                    printf("  Nombre invalido.\n");
                    pausar();
                    break;
                }
                nuevo.id = escenario_generar_id(e->escenarios, e->cant_escenarios);
                int nuevo_cant = escenario_alta(&e->escenarios, e->cant_escenarios, nuevo, &e->historial);
                if (nuevo_cant == -1) {
                    printf("  Error al agregar escenario.\n");
                } else {
                    e->cant_escenarios = nuevo_cant;
                    guardar_escenarios(e);
                    printf("  Escenario agregado con id=%d.\n", nuevo.id);
                }
                pausar();
                break;
            }
            case 2: {
                escenario_listar(e->escenarios, e->cant_escenarios);
                printf("  ID a modificar: ");
                int id = leer_entero();
                Escenario *encontrado = escenario_buscar_por_id(e->escenarios, e->cant_escenarios, id, 0);
                if (!encontrado) {
                    printf("  Escenario no encontrado.\n");
                    pausar();
                    break;
                }
                Escenario nuevo = *encontrado;
                printf("  Nuevo nombre (actual: %s): ", encontrado->nombre);
                leer_linea(nuevo.nombre, sizeof(nuevo.nombre));
                if (escenario_modificar(e->escenarios, e->cant_escenarios, id, nuevo, &e->historial)) {
                    guardar_escenarios(e);
                    printf("  Escenario modificado.\n");
                } else {
                    printf("  Error al modificar.\n");
                }
                pausar();
                break;
            }
            case 3: {
                escenario_listar(e->escenarios, e->cant_escenarios);
                printf("  ID a eliminar: ");
                int id = leer_entero();
                int nuevo_cant = escenario_baja(&e->escenarios, e->cant_escenarios, id, &e->historial);
                if (nuevo_cant == -1) {
                    printf("  Escenario no encontrado.\n");
                } else {
                    e->cant_escenarios = nuevo_cant;
                    guardar_escenarios(e);
                    printf("  Escenario eliminado.\n");
                }
                pausar();
                break;
            }
            case 4:
                escenario_listar(e->escenarios, e->cant_escenarios);
                pausar();
                break;
            case 0:
                salir = 1;
                break;
            default:
                printf("  Opcion invalida.\n");
                pausar();
        }
    }
}

/* ── Menú Presentaciones ── */

static void menu_presentaciones(Estado *e) {
    int salir = 0;
    while (!salir) {
        limpiar_pantalla();
        printf("=== GESTION DE PRESENTACIONES ===\n\n");
        printf("  1. Alta\n");
        printf("  2. Modificacion\n");
        printf("  3. Baja\n");
        printf("  4. Listar todas\n");
        printf("  5. Listar por artista\n");
        printf("  6. Listar por escenario\n");
        printf("  0. Volver\n\n");
        printf("  Opcion: ");
        int op = leer_entero();

        switch (op) {
            case 1: {
                if (e->cant_artistas == 0 || e->cant_escenarios == 0) {
                    printf("  Debe haber al menos un artista y un escenario registrados.\n");
                    pausar();
                    break;
                }
                printf("\n  Artistas disponibles:\n");
                artista_listar(e->artistas, e->cant_artistas);
                printf("  ID del artista: ");
                int id_a = leer_entero();
                if (!artista_buscar_por_id(e->artistas, e->cant_artistas, id_a, 0)) {
                    printf("  Artista no encontrado.\n");
                    pausar();
                    break;
                }

                printf("\n  Escenarios disponibles:\n");
                escenario_listar(e->escenarios, e->cant_escenarios);
                printf("  ID del escenario: ");
                int id_e = leer_entero();
                if (!escenario_buscar_por_id(e->escenarios, e->cant_escenarios, id_e, 0)) {
                    printf("  Escenario no encontrado.\n");
                    pausar();
                    break;
                }

                printf("  Hora de inicio (horas 0-23): ");
                int hh = leer_entero();
                printf("  Minutos de inicio (0-59): ");
                int mm = leer_entero();
                Horario inicio = crear_horario(hh, mm);
                if (!inicio.esValido) {
                    printf("  Horario invalido.\n");
                    pausar();
                    break;
                }

                printf("  Duracion horas (>=0): ");
                int dh = leer_entero();
                printf("  Duracion minutos (0-59): ");
                int dm = leer_entero();
                Duracion dur = crear_duracion(dh, dm);
                if (!dur.esValido) {
                    printf("  Duracion invalida.\n");
                    pausar();
                    break;
                }

                Presentacion nueva;
                nueva.id = presentacion_generar_id(e->presentaciones, e->cant_presentaciones);
                nueva.idArtista = id_a;
                nueva.idEscenario = id_e;
                nueva.inicio = inicio;
                nueva.duracion = dur;

                int nuevo_cant = presentacion_alta(&e->presentaciones, e->cant_presentaciones,
                                                   nueva, e->artistas, e->cant_artistas,
                                                   e->escenarios, e->cant_escenarios,
                                                   &e->historial);
                if (nuevo_cant == -1) {
                    printf("  No se pudo agregar la presentacion.\n");
                } else {
                    e->cant_presentaciones = nuevo_cant;
                    guardar_presentaciones(e);
                    printf("  Presentacion agregada con id=%d.\n", nueva.id);
                }
                pausar();
                break;
            }
            case 2: {
                presentacion_listar(e->presentaciones, e->cant_presentaciones,
                                    e->artistas, e->cant_artistas,
                                    e->escenarios, e->cant_escenarios);
                printf("  ID a modificar: ");
                int id = leer_entero();
                Presentacion *p = presentacion_buscar_por_id(e->presentaciones, e->cant_presentaciones, id, 0);
                if (!p) {
                    printf("  Presentacion no encontrada.\n");
                    pausar();
                    break;
                }
                Presentacion nueva = *p;

                printf("  Nuevo ID artista (actual %d): ", p->idArtista);
                int id_a = leer_entero();
                if (!artista_buscar_por_id(e->artistas, e->cant_artistas, id_a, 0)) {
                    printf("  Artista no encontrado.\n");
                    pausar();
                    break;
                }
                nueva.idArtista = id_a;

                printf("  Nuevo ID escenario (actual %d): ", p->idEscenario);
                int id_e = leer_entero();
                if (!escenario_buscar_por_id(e->escenarios, e->cant_escenarios, id_e, 0)) {
                    printf("  Escenario no encontrado.\n");
                    pausar();
                    break;
                }
                nueva.idEscenario = id_e;

                printf("  Nueva hora inicio (actual %02d): ", p->inicio.horas);
                int hh = leer_entero();
                printf("  Nuevos minutos inicio (actual %02d): ", p->inicio.minutos);
                int mm = leer_entero();
                Horario inicio = crear_horario(hh, mm);
                if (!inicio.esValido) {
                    printf("  Horario invalido.\n");
                    pausar();
                    break;
                }
                nueva.inicio = inicio;

                printf("  Nueva duracion horas (actual %d): ", p->duracion.horas);
                int dh = leer_entero();
                printf("  Nueva duracion minutos (actual %02d): ", p->duracion.minutos);
                int dm = leer_entero();
                Duracion dur = crear_duracion(dh, dm);
                if (!dur.esValido) {
                    printf("  Duracion invalida.\n");
                    pausar();
                    break;
                }
                nueva.duracion = dur;

                if (presentacion_modificar(&e->presentaciones, e->cant_presentaciones,
                                           id, nueva,
                                           e->artistas, e->cant_artistas,
                                           e->escenarios, e->cant_escenarios,
                                           &e->historial)) {
                    guardar_presentaciones(e);
                    printf("  Presentacion modificada.\n");
                } else {
                    printf("  No se pudo modificar la presentacion.\n");
                }
                pausar();
                break;
            }
            case 3: {
                presentacion_listar(e->presentaciones, e->cant_presentaciones,
                                    e->artistas, e->cant_artistas,
                                    e->escenarios, e->cant_escenarios);
                printf("  ID a eliminar: ");
                int id = leer_entero();
                int nuevo_cant = presentacion_baja(&e->presentaciones, e->cant_presentaciones,
                                                   id, &e->historial);
                if (nuevo_cant == -1) {
                    printf("  Presentacion no encontrada.\n");
                } else {
                    e->cant_presentaciones = nuevo_cant;
                    guardar_presentaciones(e);
                    printf("  Presentacion eliminada.\n");
                }
                pausar();
                break;
            }
            case 4:
                presentacion_listar(e->presentaciones, e->cant_presentaciones,
                                    e->artistas, e->cant_artistas,
                                    e->escenarios, e->cant_escenarios);
                pausar();
                break;
            case 5: {
                artista_listar(e->artistas, e->cant_artistas);
                printf("  ID del artista: ");
                int id = leer_entero();
                Artista *a = artista_buscar_por_id(e->artistas, e->cant_artistas, id, 0);
                if (!a) {
                    printf("  Artista no encontrado.\n");
                    pausar();
                    break;
                }
                printf("\n  Presentaciones de %s:\n", a->nombre);
                presentacion_listar_por_artista(e->presentaciones, e->cant_presentaciones,
                                                id, e->artistas, e->cant_artistas,
                                                e->escenarios, e->cant_escenarios);
                pausar();
                break;
            }
            case 6: {
                escenario_listar(e->escenarios, e->cant_escenarios);
                printf("  ID del escenario: ");
                int id = leer_entero();
                Escenario *esc = escenario_buscar_por_id(e->escenarios, e->cant_escenarios, id, 0);
                if (!esc) {
                    printf("  Escenario no encontrado.\n");
                    pausar();
                    break;
                }
                printf("\n  Presentaciones en %s:\n", esc->nombre);
                presentacion_listar_por_escenario(e->presentaciones, e->cant_presentaciones,
                                                  id, e->artistas, e->cant_artistas,
                                                  e->escenarios, e->cant_escenarios);
                pausar();
                break;
            }
            case 0:
                salir = 1;
                break;
            default:
                printf("  Opcion invalida.\n");
                pausar();
        }
    }
}

static void crear_directorio_data(void) {
#ifdef _WIN32
    mkdir("data");
#else
    mkdir("data", 0755);
#endif
}

/* ── Main ── */

int main(void) {
    Estado e = {0};
    pila_inicializar(&e.historial);

    crear_directorio_data();
    cargar_artistas(&e);
    cargar_escenarios(&e);
    cargar_presentaciones(&e);

    int salir = 0;
    while (!salir) {
        limpiar_pantalla();
        printf("===========================================\n");
        printf("   SISTEMA DE GESTION DE FESTIVAL\n");
        printf("===========================================\n\n");
        printf("  1. Gestion de Artistas\n");
        printf("  2. Gestion de Escenarios\n");
        printf("  3. Gestion de Presentaciones\n");
        printf("  4. Listar presentaciones por Artista\n");
        printf("  5. Listar presentaciones por Escenario\n");
        printf("  6. Exportar listado a archivo .txt\n");
        printf("  7. Ver historial de operaciones\n");
        printf("  0. Salir\n\n");
        printf("  Opcion: ");
        int op = leer_entero();

        switch (op) {
            case 1: menu_artistas(&e); break;
            case 2: menu_escenarios(&e); break;
            case 3: menu_presentaciones(&e); break;
            case 4: {
                limpiar_pantalla();
                printf("=== PRESENTACIONES POR ARTISTA ===\n\n");
                artista_listar(e.artistas, e.cant_artistas);
                printf("  ID del artista: ");
                int id = leer_entero();
                Artista *a = artista_buscar_por_id(e.artistas, e.cant_artistas, id, 0);
                if (!a) {
                    printf("  Artista no encontrado.\n");
                } else {
                    printf("\n  Presentaciones de %s:\n", a->nombre);
                    presentacion_listar_por_artista(e.presentaciones, e.cant_presentaciones,
                                                    id, e.artistas, e.cant_artistas,
                                                    e.escenarios, e.cant_escenarios);
                }
                pausar();
                break;
            }
            case 5: {
                limpiar_pantalla();
                printf("=== PRESENTACIONES POR ESCENARIO ===\n\n");
                escenario_listar(e.escenarios, e.cant_escenarios);
                printf("  ID del escenario: ");
                int id = leer_entero();
                Escenario *esc = escenario_buscar_por_id(e.escenarios, e.cant_escenarios, id, 0);
                if (!esc) {
                    printf("  Escenario no encontrado.\n");
                } else {
                    printf("\n  Presentaciones en %s:\n", esc->nombre);
                    presentacion_listar_por_escenario(e.presentaciones, e.cant_presentaciones,
                                                      id, e.artistas, e.cant_artistas,
                                                      e.escenarios, e.cant_escenarios);
                }
                pausar();
                break;
            }
            case 6: exportar_listado(&e); break;
            case 7: menu_historial(&e); break;
            case 0:
                guardar_todo(&e);
                salir = 1;
                break;
            default:
                printf("  Opcion invalida.\n");
                pausar();
        }
    }

    free(e.artistas);
    free(e.escenarios);
    free(e.presentaciones);
    pila_destruir(&e.historial);

    printf("\n  Hasta pronto.\n\n");
    return 0;
}
