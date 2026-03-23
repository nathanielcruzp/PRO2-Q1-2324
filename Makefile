OPCIONS = -D_JUDGE_ -D_GLIBCXX_DEBUG -O2 -Wall -Wextra -Werror -Wno-sign-compare -std=c++11 -fno-extended-identifiers

all: Bicicleta.o Estacion.o Sistema.o program.o program.exe

tar: program.cc Sistema.cc Estacion.cc Bicicleta.cc Sistema.hh Estacion.hh Bicicleta.hh html.zip just.pdf Makefile
	tar -cvf practica.tar program.cc Sistema.cc Estacion.cc Bicicleta.cc Sistema.hh Estacion.hh Bicicleta.hh html.zip just.pdf Makefile

program.exe: program.o Sistema.o Estacion.o Bicicleta.o
	g++ -o program.exe *.o

Sistema.o: Sistema.cc Sistema.hh Estacion.hh Bicicleta.hh BinTree.hh
	g++ -c Sistema.cc $(OPCIONS) 

Estacion.o: Estacion.cc Estacion.hh Bicicleta.hh
	g++ -c Estacion.cc $(OPCIONS)

Bicicleta.o: Bicicleta.cc Bicicleta.hh
	g++ -c Bicicleta.cc $(OPCIONS)

program.o: program.cc Sistema.hh
	g++ -c program.cc $(OPCIONS)

clean:
	rm -f *.o
	rm -f *.exe
