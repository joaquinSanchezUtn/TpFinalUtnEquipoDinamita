# Sistema de Gestión de Festival de Música

## Descripción

Sistema en C para administrar un festival de música. Permite gestionar artistas, escenarios y presentaciones con validación de solapamientos de horarios, persistencia en archivos binarios e historial de operaciones mediante una pila genérica.

## Integrantes del grupo

- Integrante 1
- Integrante 2
- Integrante 3

## Compilación

Requiere `gcc` y `make`. En Windows, usar MinGW, MSYS2 o WSL.

```bash
make
```

Para limpiar los objetos y el ejecutable:

```bash
make clean
```

## Ejecución

```bash
./festival
```

En Windows con MinGW:

```bash
festival.exe
```

## Funcionalidades principales

| Opción | Descripción |
|--------|-------------|
| 1 | **Artistas**: alta, modificación, baja y listado ordenado alfabéticamente |
| 2 | **Escenarios**: alta, modificación, baja y listado ordenado alfabéticamente |
| 3 | **Presentaciones**: alta, modificación, baja con validación de solapamiento |
| 4 | **Por artista**: presentaciones de un artista ordenadas por horario |
| 5 | **Por escenario**: presentaciones en un escenario ordenadas por horario |
| 6 | **Exportar**: cualquier listado se guarda en un archivo `.txt` con fecha |
| 7 | **Historial**: registro de todas las operaciones realizadas |
| 0 | Salir (guarda automáticamente) |

## Reglas de negocio

- Un escenario no puede tener dos presentaciones con horarios solapados.
- Un artista no puede estar en dos escenarios con horarios solapados.
- Los datos se persisten automáticamente en `data/` al guardar o salir.

## Estructura del proyecto

```
festival/
├── Makefile
├── include/          # Headers con documentación de cada función
│   ├── artista.h
│   ├── escenario.h
│   ├── presentacion.h
│   ├── horario.h
│   ├── duracion.h
│   └── pila.h
├── src/              # Implementaciones
│   ├── main.c
│   ├── artista.c
│   ├── escenario.c
│   ├── presentacion.c
│   ├── horario.c
│   ├── duracion.c
│   └── pila.c
└── data/             # Archivos .dat generados automáticamente
```
