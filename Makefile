CC = gcc
CFLAGS = 
LIBS = -lm
INSTALLDIR=/usr/local/

objects = salut.o

all : $(objects)
	$(CC) $(CFLAGS) -o salut $(objects) $(LIBS)

install: all
	mkdir -p $(INSTALLDIR)bin
	mv salut $(INSTALLDIR)bin/
	mkdir -p $(INSTALLDIR)share/doc/salut
	mv README $(INSTALLDIR)share/doc/salut/
	mv LICENSE $(INSTALLDIR)share/doc/salut/
	mv examples.html $(INSTALLDIR)share/doc/salut/
	mv *.png $(INSTALLDIR)share/doc/salut/
	
clean:
	rm -f *.o
	rm -f salut

cleaner: clean 
	rm -f core.*
	rm -f *~
