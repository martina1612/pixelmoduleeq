CC         = g++ 
CFLAGS     = --std=c++11 -g -Wall
CFLAGSROOT = `root-config --cflags --glibs`

all: fileMaker

pixelClusterNtuple.o: pixelClusterNtuple.C
	$(CC) $(CFLAGS) -c pixelClusterNtuple.C $(CFLAGSROOT)
	
fitClass.o: fitClass.cxx
	$(CC) $(CFLAGS) -c fitClass.cxx $(CFLAGSROOT)
	
Atlas_style.o: Atlas_style.cxx
	$(CC) $(CFLAGS) -c Atlas_style.cxx $(CFLAGSROOT)

fileMaker : fileMaker.cxx pixelClusterNtuple.o fitClass.o Atlas_style.o
	$(CC) $(CFLAGS) -o fileMaker fileMaker.cxx pixelClusterNtuple.o fitClass.o Atlas_style.o $(CFLAGSROOT)

clean:
	rm *.o
