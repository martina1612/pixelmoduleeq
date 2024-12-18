CC         = g++ 
CFLAGS     = --std=c++11 -g -Wall
CFLAGSROOT = `root-config --cflags --glibs`

all: pixelClusterNtuple

pixelClusterNtuple.o: pixelClusterNtuple.C
	$(CC) $(CFLAGS) -c pixelClusterNtuple.C $(CFLAGSROOT)

pixelClusterNtuple : pixelClusterNtuple.cxx pixelClusterNtuple.o
	$(CC) $(CFLAGS) -o pixelClusterNtuple pixelClusterNtuple.cxx pixelClusterNtuple.o $(CFLAGSROOT)

pixelClusterNtuple_debug : pixelClusterNtuple_debug.cxx pixelClusterNtuple.o
	$(CC) $(CFLAGS) -o pixelClusterNtuple_debug pixelClusterNtuple_debug.cxx pixelClusterNtuple.o $(CFLAGSROOT)
clean:
	rm *.o
