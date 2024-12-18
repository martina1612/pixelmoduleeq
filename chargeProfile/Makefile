CC         = g++ 
CFLAGS     = --std=c++11 -g -Wall
CFLAGSROOT = `root-config --cflags --glibs`

all: pixelClusterNtuple

pixelClusterNtuple.o: pixelClusterNtuple.C
	$(CC) $(CFLAGS) -c pixelClusterNtuple.C $(CFLAGSROOT)

Atlas_style.o: Atlas_style.cxx
	$(CC) $(CFLAGS) -c Atlas_style.cxx $(CFLAGSROOT)

pixelClusterNtuple : pixelClusterNtuple.cxx pixelClusterNtuple.o Atlas_style.o
	$(CC) $(CFLAGS) -o pixelClusterNtuple pixelClusterNtuple.cxx pixelClusterNtuple.o Atlas_style.o $(CFLAGSROOT)

pixelClusterNtuple_debug : pixelClusterNtuple_debug.cxx pixelClusterNtuple.o Atlas_style.o
	$(CC) $(CFLAGS) -o pixelClusterNtuple_debug pixelClusterNtuple_debug.cxx pixelClusterNtuple.o Atlas_style.o $(CFLAGSROOT)
	
clean:
	rm *.o
