CC         = g++ 
CFLAGS     = --std=c++11 -g -Wall
CFLAGSROOT = `root-config --cflags --glibs`

all: histoFit

fitClass.o: fitClass.cxx
	$(CC) $(CFLAGS) -c fitClass.cxx $(CFLAGSROOT)
	
Atlas_style.o: Atlas_style.cxx
	$(CC) $(CFLAGS) -c Atlas_style.cxx $(CFLAGSROOT)

histoFit : histoFit.cxx fitClass.o Atlas_style.o
	$(CC) $(CFLAGS) -o histoFit histoFit.cxx fitClass.o Atlas_style.o $(CFLAGSROOT)

clean:
	rm *.o
