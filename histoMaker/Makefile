CC         = g++ 
CFLAGS     = --std=c++11 -g -Wall
CFLAGSROOT = `root-config --cflags --glibs`

all: histoMaker profilePlot

pixelClusterNtuple.o: pixelClusterNtuple.C
	$(CC) $(CFLAGS) -c pixelClusterNtuple.C $(CFLAGSROOT)
	
Atlas_style.o: Atlas_style.cxx
	$(CC) $(CFLAGS) -c Atlas_style.cxx $(CFLAGSROOT)

histoMaker : histoMaker.cxx pixelClusterNtuple.o
	$(CC) $(CFLAGS) -o histoMaker histoMaker.cxx pixelClusterNtuple.o $(CFLAGSROOT)
	
profilePlot : profilePlot.cxx Atlas_style.o
	$(CC) $(CFLAGS) -o profilePlot profilePlot.cxx Atlas_style.o $(CFLAGSROOT)

clean:
	rm *.o
