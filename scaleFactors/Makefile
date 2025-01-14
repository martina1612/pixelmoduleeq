CC         = g++ 
CFLAGS     = --std=c++11 -g -Wall
CFLAGSROOT = `root-config --cflags --glibs`

all: scaleFactors readTree plotTree

pixelClusterNtuple.o: pixelClusterNtuple.C
	$(CC) $(CFLAGS) -c pixelClusterNtuple.C $(CFLAGSROOT)
	
Atlas_style.o: Atlas_style.cxx
	$(CC) $(CFLAGS) -c Atlas_style.cxx $(CFLAGSROOT)

scaleFactors : scaleFactors.cxx pixelClusterNtuple.o Atlas_style.o
	$(CC) $(CFLAGS) -o scaleFactors scaleFactors.cxx pixelClusterNtuple.o Atlas_style.o $(CFLAGSROOT)
	
readTree : readTree.cxx
	$(CC) $(CFLAGS) -o readTree readTree.cxx $(CFLAGSROOT)

plotTree : plotTree.cxx Atlas_style.o
	$(CC) $(CFLAGS) -o plotTree plotTree.cxx Atlas_style.o $(CFLAGSROOT)

clean:
	rm *.o
