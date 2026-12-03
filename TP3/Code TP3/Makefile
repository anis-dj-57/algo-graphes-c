# Detection automatique Windows (cmd.exe) vs Linux/macOS
ifeq ($(OS),Windows_NT)
    ifneq ($(wildcard C:/msys64/ucrt64/bin/gcc.exe),)
        CC = C:/msys64/ucrt64/bin/gcc.exe
    else
        CC = gcc
    endif
    EXEC = tp3.exe
    RM   = del /Q /F
    RUN  = tp3.exe
else
    CC   = gcc
    EXEC = tp3
    RM   = rm -f
    RUN  = ./tp3
endif

CFLAGS  = -Wall -Wextra -Werror -std=c99 -pedantic -g
OBJ     = arbre.o graphnimp.o graph.o main.o

.PHONY: all clean mrproper run

all: $(EXEC)

# Phase d'edition de liens : rassemble les fichiers objets (.o) en un executable
$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Phase de compilation separee : chaque fichier source (.c) est compile en (.o)
arbre.o: arbre.c arbre.h
	$(CC) $(CFLAGS) -c arbre.c -o arbre.o

graphnimp.o: graphnimp.c graphnimp.h
	$(CC) $(CFLAGS) -c graphnimp.c -o graphnimp.o

graph.o: graph.c graph.h
	$(CC) $(CFLAGS) -c graph.c -o graph.o

main.o: main.c arbre.h graphnimp.h graph.h
	$(CC) $(CFLAGS) -c main.c -o main.o

run: $(EXEC)
	$(RUN) --tout

clean:
	$(RM) $(OBJ)

mrproper: clean
	$(RM) $(EXEC)