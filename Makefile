# Makefile - Projet B2 ESGI : reseau de neurones en C (EcoSmart Building)
# make       : compile le projet
# make run   : compile puis lance le programme
# make clean : supprime les fichiers compiles

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -Iinclude
LDLIBS  = -lm

SRC     = src/main.c src/csv.c src/reseau.c src/apprentissage.c
OBJ     = $(SRC:.c=.o)
EXEC    = energie

# Commandes differentes sous Windows (cmd) et sous Linux
ifeq ($(OS),Windows_NT)
    RM       = del /Q /F
    A_SUPPR  = $(subst /,\,$(OBJ)) $(EXEC).exe
    LANCER   = $(EXEC).exe
else
    RM       = rm -f
    A_SUPPR  = $(OBJ) $(EXEC)
    LANCER   = ./$(EXEC)
endif

all: $(EXEC)

# Edition de liens : assemble les .o en un executable
$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) $(LDLIBS)

# Compilation de chaque .c en .o (recompile si le .c ou un .h change)
src/%.o: src/%.c $(wildcard include/*.h)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(EXEC)
	$(LANCER)

clean:
	-$(RM) $(A_SUPPR)

.PHONY: all run clean
