CC         = g++ 
CFLAGS     = --std=c++11 -g -Wall
CFLAGSROOT = `root-config --cflags --glibs`

all: mapMaker

Atlas_style.o: Atlas_style.cxx
	$(CC) $(CFLAGS) -c Atlas_style.cxx $(CFLAGSROOT)

mapMaker : mapMaker.cxx Atlas_style.o
	$(CC) $(CFLAGS) -o mapMaker mapMaker.cxx Atlas_style.o $(CFLAGSROOT)

clean:
	rm *.o
