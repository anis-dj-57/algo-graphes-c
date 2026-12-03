# Détection automatique Windows (cmd.exe) vs Linux/macOS
ifeq ($(OS),Windows_NT)
    ifneq ($(wildcard C:/msys64/ucrt64/bin/gcc.exe),)
        CC = C:/msys64/ucrt64/bin/gcc.exe
    else
        CC = gcc
    endif
    EXEC = maListe.exe
    RM   = del /Q /F
    RUN  = maListe.exe
else
    CC   = gcc
    EXEC = maListe
    RM   = rm -f
    RUN  = ./maListe
endif

CFLAGS  = -Wall -Wextra -Werror -std=c99 -pedantic -g
OBJ     = liste.o arbre.o graphe.o maListe.o

.PHONY: all clean mrproper run

all: $(EXEC)

# Phase d'édition de liens : rassemble les fichiers objets (.o) en un exécutable
$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Phase de compilation séparée : chaque fichier source (.c) est compilé en (.o)
liste.o: liste.c liste.h
	$(CC) $(CFLAGS) -c liste.c -o liste.o

arbre.o: arbre.c arbre.h
	$(CC) $(CFLAGS) -c arbre.c -o arbre.o

graphe.o: graphe.c graphe.h
	$(CC) $(CFLAGS) -c graphe.c -o graphe.o

maListe.o: maListe.c liste.h arbre.h graphe.h
	$(CC) $(CFLAGS) -c maListe.c -o maListe.o

run: $(EXEC)
	$(RUN) --tout

clean:
	$(RM) $(OBJ)

mrproper: clean
	$(RM) $(EXEC)