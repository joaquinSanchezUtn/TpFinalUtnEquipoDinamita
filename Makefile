CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -Iinclude
SRC     = src/main.c src/artista.c src/escenario.c src/presentacion.c \
          src/horario.c src/duracion.c src/pila.c
OBJ     = $(SRC:.c=.o)
TARGET  = festival

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /Q src\*.o $(TARGET).exe 2>nul || rm -f src/*.o $(TARGET)

.PHONY: all clean
