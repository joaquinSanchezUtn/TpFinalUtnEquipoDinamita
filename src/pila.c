#include <stdlib.h>
#include <string.h>
#include "pila.h"

void pila_inicializar(Pila *p) {
    p->tope = NULL;
    p->cantidad = 0;
}

int pila_apilar(Pila *p, void *dato, size_t tam_dato) {
    NodoPila *nodo = malloc(sizeof(NodoPila));
    if (!nodo) return 0;

    nodo->dato = malloc(tam_dato);
    if (!nodo->dato) {
        free(nodo);
        return 0;
    }

    memcpy(nodo->dato, dato, tam_dato);
    nodo->siguiente = p->tope;
    p->tope = nodo;
    p->cantidad++;
    return 1;
}

int pila_desapilar(Pila *p, void *destino, size_t tam_dato) {
    if (pila_esta_vacia(p)) return 0;

    NodoPila *nodo = p->tope;
    memcpy(destino, nodo->dato, tam_dato);
    p->tope = nodo->siguiente;
    free(nodo->dato);
    free(nodo);
    p->cantidad--;
    return 1;
}

int pila_esta_vacia(const Pila *p) {
    return p->tope == NULL;
}

int pila_cantidad(const Pila *p) {
    return p->cantidad;
}

void pila_imprimir_recursivo(NodoPila *nodo, void (*imprimir)(void *)) {
    if (!nodo) return;
    imprimir(nodo->dato);
    pila_imprimir_recursivo(nodo->siguiente, imprimir);
}

void pila_destruir(Pila *p) {
    NodoPila *actual = p->tope;
    while (actual) {
        NodoPila *siguiente = actual->siguiente;
        free(actual->dato);
        free(actual);
        actual = siguiente;
    }
    p->tope = NULL;
    p->cantidad = 0;
}
