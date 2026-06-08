#ifndef PILA_H
#define PILA_H

#include <stddef.h>

// Nodo interno de la pila; no usar directamente desde módulos externos.
typedef struct stNodoPila {
    void *dato;
    struct stNodoPila *siguiente;
} NodoPila;

// Pila genérica de punteros void*.
typedef struct stPila {
    NodoPila *tope;
    int cantidad;
} Pila;

// Inicializa una pila vacía.
void pila_inicializar(Pila *p);

// Apila una copia de `dato` de `tam_dato` bytes. Retorna 1 si tuvo éxito, 0 si falló.
int pila_apilar(Pila *p, void *dato, size_t tam_dato);

// Copia el tope en `destino` y lo desapila. Retorna 1 si tuvo éxito, 0 si la pila está vacía.
int pila_desapilar(Pila *p, void *destino, size_t tam_dato);

// Retorna 1 si la pila está vacía, 0 en caso contrario.
int pila_esta_vacia(const Pila *p);

// Retorna la cantidad de elementos en la pila.
int pila_cantidad(const Pila *p);

// Imprime recursivamente todos los elementos de la pila usando la función `imprimir` provista.
void pila_imprimir_recursivo(NodoPila *nodo, void (*imprimir)(void *));

// Libera toda la memoria de la pila.
void pila_destruir(Pila *p);

#endif
