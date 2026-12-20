CC=g++
CFLAGS=-g

SDLINCLUDE="C:\Users\Miguel\Code\SDL3-devel-3.4.22-mingw\SDL3-3.4.22\x86_64-w64-mingw32\include"
SDLLIB="C:\Users\Miguel\Code\SDL3-devel-3.4.22-mingw\SDL3-3.4.22\x86_64-w64-mingw32\lib"

OBJ=build/obj
LIB=build/lib

EXECUTABLES=setup
OBJECTS=$(OBJ)/setup.o

.PHONY:
	all clean

all: $(EXECUTABLES)

clean: 
	rm -rf build/obj $EXECUTABLES

$(OBJ):
	mkdir -p $(OBJ)

$(OBJ)/setup.o : setup.cpp | $(OBJ)
	$(CC) $(CFLAGS) -I. -I$(SDLINCLUDE) -c setup.cpp -o $(OBJ)/setup.o 

setup: $(OBJ)/setup.o 
	$(CC) $(CFLAGS) -L$(LIB) $(OBJ)/setup.o -o setup -lSDL3