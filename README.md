# Sistema de Gestión de Festival de Música

## Descripción

Sistema en C para administrar un festival de música. Permite gestionar artistas, escenarios y presentaciones con validación de solapamientos de horarios, persistencia en archivos binarios e historial de operaciones mediante una pila genérica.

## Integrantes del grupo

- Integrante 1
- Integrante 2
- Integrante 3

## Compilación

```bash
make
```

## Ejecución

```bash
./festival
```

## Funcionalidades principales

- **Artistas**: alta, modificación, baja y listado ordenado alfabéticamente
- **Escenarios**: alta, modificación, baja y listado ordenado alfabéticamente
- **Presentaciones**: alta, modificación, baja con validación de solapamiento de horarios
- **Listados por artista**: presentaciones de un artista ordenadas por horario
- **Listados por escenario**: presentaciones en un escenario ordenadas por horario
- **Exportación**: cualquier listado puede exportarse a archivo `.txt`
- **Historial**: registro de operaciones (altas, bajas, modificaciones) consultable en cualquier momento
- **Persistencia**: datos guardados automáticamente en archivos `.dat` binarios
