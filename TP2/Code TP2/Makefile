# Détection automatique Windows (cmd.exe) vs Linux/macOS
ifeq ($(OS),Windows_NT)
    ifneq ($(wildcard C:/msys64/ucrt64/bin/gcc.exe),)
        CC = C:/msys64/ucrt64/bin/gcc.exe
    else
        CC = gcc
    endif
    EXEC = tp2.exe
    RM   = del /Q /F
    RUN  = tp2.exe
else
    CC   = gcc
    EXEC = tp2
    RM   = rm -f
    RUN  = ./tp2
endif

CFLAGS  = -Wall -Wextra -Werror -std=c99 -pedantic -g
OBJ     = graph.o arbre.o main.o

.PHONY: all clean mrproper run

all: $(EXEC)

# Phase d'édition de liens : rassemble les fichiers objets (.o) en un exécutable
$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Phase de compilation séparée : chaque fichier source (.c) est compilé en (.o)
graph.o: graph.c graph.h
	$(CC) $(CFLAGS) -c graph.c -o graph.o

arbre.o: arbre.c arbre.h
	$(CC) $(CFLAGS) -c arbre.c -o arbre.o

main.o: main.c graph.h arbre.h
	$(CC) $(CFLAGS) -c main.c -o main.o

run: $(EXEC)
	$(RUN) --tout

clean:
	$(RM) $(OBJ)

mrproper: clean
	$(RM) $(EXEC)