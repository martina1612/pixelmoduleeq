CC         = g++ 
CFLAGS     = --std=c++11 -g -Wall
CFLAGSROOT = `root-config --cflags --glibs`

all: chargeProfile

pixelClusterNtuple.o: pixelClusterNtuple.C
	$(CC) $(CFLAGS) -c pixelClusterNtuple.C $(CFLAGSROOT)

Atlas_style.o: Atlas_style.cxx
	$(CC) $(CFLAGS) -c Atlas_style.cxx $(CFLAGSROOT)

fitClass.o: fitClass.cxx
	$(CC) $(CFLAGS) -c fitClass.cxx $(CFLAGSROOT)

chargeProfile : chargeProfile.cxx pixelClusterNtuple.o Atlas_style.o fitClass.o
	$(CC) $(CFLAGS) -o chargeProfile chargeProfile.cxx pixelClusterNtuple.o fitClass.o Atlas_style.o $(CFLAGSROOT)

clean:
	rm *.o
