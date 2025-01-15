CC         = g++ 
CFLAGS     = --std=c++11 -g -Wall
CFLAGSROOT = `root-config --cflags --glibs`

all: histoMaker profilePlot

pixelClusterNtuple.o: pixelClusterNtuple.C
	$(CC) $(CFLAGS) -c pixelClusterNtuple.C $(CFLAGSROOT)

histoMaker : histoMaker.cxx pixelClusterNtuple.o
	$(CC) $(CFLAGS) -o histoMaker histoMaker.cxx pixelClusterNtuple.o $(CFLAGSROOT)
	
profilePlot : profilePlot.cxx
	$(CC) $(CFLAGS) -o profilePlot profilePlot.cxx $(CFLAGSROOT)

clean:
	rm *.o
