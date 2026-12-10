
# Makefile - La revanche de Snoopy
#   make            : compile le jeu
#   make clean      : supprime les fichiers compiles

CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -O2
SRC     = main.c console.c niveau.c jeu.c affichage.c sauvegarde.c scores.c
OBJ     = $(SRC:.c=.o)
EXE     = snoopy

all: $(EXE)

$(EXE): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

%.o: %.c config.h console.h niveau.h jeu.h affichage.h sauvegarde.h scores.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXE) $(EXE).exe

.PHONY: all clean