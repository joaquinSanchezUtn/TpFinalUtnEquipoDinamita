#ifndef PRESENTACION_H
#define PRESENTACION_H

#include <stdio.h>
#include "horario.h"
#include "duracion.h"
#include "artista.h"
#include "escenario.h"
#include "pila.h"

// Representa la actuación de un artista en un escenario con horario y duración.
typedef struct stPresentacion {
    int id;
    int idArtista;
    int idEscenario;
    Horario inicio;
    Duracion duracion;
} Presentacion;

// Crea una Presentacion inválida (id=-1) para usar como centinela de error.
Presentacion presentacion_invalida(void);

// Retorna 1 si la presentacion tiene id distinto de -1.
int presentacion_es_valida(Presentacion p);

// Calcula el minuto de inicio de la presentacion.
int presentacion_inicio_minutos(Presentacion p);

// Calcula el minuto de fin de la presentacion.
int presentacion_fin_minutos(Presentacion p);

// Retorna 1 si dos presentaciones se solapan en el tiempo.
int presentacion_se_solapan(Presentacion a, Presentacion b);

// Valida que la nueva presentacion no se solape con ninguna del mismo escenario.
// Retorna 1 si el escenario está disponible, 0 si hay solapamiento.
int presentacion_escenario_disponible(Presentacion *presentaciones, int cantidad,
                                      Presentacion nueva, int id_excluir);

// Valida que el artista no tenga solapamiento en otro escenario.
// Retorna 1 si el artista está disponible, 0 si hay solapamiento.
int presentacion_artista_disponible(Presentacion *presentaciones, int cantidad,
                                    Presentacion nueva, int id_excluir);

// Agrega una presentacion al arreglo dinámico. Retorna el nuevo tamaño o -1 si falló.
int presentacion_alta(Presentacion **presentaciones, int cantidad, Presentacion nueva,
                      Artista *artistas, int cant_artistas,
                      Escenario *escenarios, int cant_escenarios,
                      Pila *historial);

// Modifica la presentacion con el id dado. Retorna 1 si tuvo éxito, 0 en caso contrario.
int presentacion_modificar(Presentacion **presentaciones, int cantidad, int id,
                           Presentacion nueva,
                           Artista *artistas, int cant_artistas,
                           Escenario *escenarios, int cant_escenarios,
                           Pila *historial);

// Elimina la presentacion con el id dado. Retorna el nuevo tamaño o -1 si no encontró.
int presentacion_baja(Presentacion **presentaciones, int cantidad, int id, Pila *historial);

// Busca recursivamente una presentacion por id. Retorna un puntero o NULL.
Presentacion *presentacion_buscar_por_id(Presentacion *presentaciones, int cantidad,
                                         int id, int indice);

// Ordena el arreglo de presentaciones por horario de inicio (bubble sort).
void presentacion_ordenar_por_inicio(Presentacion *presentaciones, int cantidad);

// Imprime todas las presentaciones ordenadas por inicio, mostrando nombres de artista y escenario.
void presentacion_listar(Presentacion *presentaciones, int cantidad,
                         Artista *artistas, int cant_artistas,
                         Escenario *escenarios, int cant_escenarios);

// Imprime presentaciones filtradas por idArtista, ordenadas por inicio.
void presentacion_listar_por_artista(Presentacion *presentaciones, int cantidad,
                                     int id_artista,
                                     Artista *artistas, int cant_artistas,
                                     Escenario *escenarios, int cant_escenarios);

// Imprime presentaciones filtradas por idEscenario, ordenadas por inicio.
void presentacion_listar_por_escenario(Presentacion *presentaciones, int cantidad,
                                       int id_escenario,
                                       Artista *artistas, int cant_artistas,
                                       Escenario *escenarios, int cant_escenarios);

// Exporta todas las presentaciones a un archivo de texto ya abierto.
void presentacion_exportar(Presentacion *presentaciones, int cantidad,
                           Artista *artistas, int cant_artistas,
                           Escenario *escenarios, int cant_escenarios,
                           FILE *archivo);

// Exporta presentaciones por artista a un archivo de texto ya abierto.
void presentacion_exportar_por_artista(Presentacion *presentaciones, int cantidad,
                                       int id_artista,
                                       Artista *artistas, int cant_artistas,
                                       Escenario *escenarios, int cant_escenarios,
                                       FILE *archivo);

// Exporta presentaciones por escenario a un archivo de texto ya abierto.
void presentacion_exportar_por_escenario(Presentacion *presentaciones, int cantidad,
                                         int id_escenario,
                                         Artista *artistas, int cant_artistas,
                                         Escenario *escenarios, int cant_escenarios,
                                         FILE *archivo);

// Genera un nuevo id único para presentaciones.
int presentacion_generar_id(Presentacion *presentaciones, int cantidad);

#endif
