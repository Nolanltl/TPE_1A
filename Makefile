CC       = gcc
PROJET   = PROJET_FONDEMENTS
MODULE   = $(PROJET)/MODULE_IMAGE
IMAGES   = $(PROJET)/IMAGES

CFLAGS   = -Wall -Wextra -g -Iinclude -I$(MODULE)/include
LIBIMAGE = $(MODULE)/libimage.a

# Un .o par fichier de src/ (moment.c, puis RAG.c, ...), dans build/
SRC      = $(wildcard src/*.c)
OBJ      = $(SRC:src/%.c=build/%.o)
# Le test inclut RAG.c (acces a struct RAG) : on ne lie ni RAG.o ni le main du projet
OBJ_LIB  = $(filter-out build/RAG.o build/main.o,$(OBJ))

all: build/segmentation

test: build/test_projet
	./build/test_projet

# Les objets suivis par Git peuvent être plus récents que leurs sources mais obsolètes.
FORCE:

build/segmentation: $(OBJ) $(LIBIMAGE)
	$(CC) -o $@ $(OBJ) $(LIBIMAGE) -lm

build/test_projet: build/test_projet.o $(OBJ_LIB) $(LIBIMAGE)
	$(CC) -o $@ build/test_projet.o $(OBJ_LIB) $(LIBIMAGE) -lm

build/test_projet.o: tests/test_projet.c $(wildcard src/*.c) $(wildcard include/*.h) FORCE | build
	$(CC) $(CFLAGS) -DIMAGES_DIR=\"$(IMAGES)\" -c $< -o $@

build/%.o: src/%.c $(wildcard include/*.h) FORCE | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build/*

IMG ?= $(IMAGES)/lenna.ppm

build/bench: tests/bench.c $(filter-out build/main.o,$(OBJ)) $(LIBIMAGE) | build
	$(CC) $(CFLAGS) -o $@ $^ -lm

bench: build/bench
	./build/bench $(IMG) > build/temps.dat
	gnuplot tests/courbe.gp
	
.PHONY: all test clean FORCE