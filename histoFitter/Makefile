CC         = g++ 
CFLAGS     = --std=c++11 -g -Wall
CFLAGSROOT = `root-config --cflags --glibs`

all: histoFit

fitClass.o: fitClass.cxx
	$(CC) $(CFLAGS) -c fitClass.cxx $(CFLAGSROOT)

histoFit : histoFit.cxx fitClass.o
	$(CC) $(CFLAGS) -o histoFit histoFit.cxx fitClass.o $(CFLAGSROOT)

clean:
	rm *.o
