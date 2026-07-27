# Compilateur et flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c17 $(shell pkg-config --cflags sdl2)
LDFLAGS = $(shell pkg-config --libs sdl2)

# Fichiers sources et exécutable
SRC = main.c \
	  visuals/rendering.c \
	objets/pendule.c \
	objets/spring.c \
	objets/forces.c
OBJ = $(SRC:.c=.o)
EXEC = simulation

# Règles
all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC)

rebuild: clean all

.PHONY: all clean rebuild