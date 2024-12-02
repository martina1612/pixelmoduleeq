# pixelmoduleEq

## Getting started
```
cd $working_directory
git clone https://gitlab.cern.ch/mressego/pixelmoduleeq.git
cd pixelmoduleEq
git checkout devel
```
## Name & Description
- **histoMaker**: a module devoted to read Dario's nTuple and make dEdx histograms. It allows to access to cluster-level informations (size, local Theta&Phi, etaModule, phiModule of the hits) as well. Histograms are produced per each layer-etaModule and layer-etaSlice. All are saved in a root file with the following naming convention: "HistoFile_Run_" + $RunNumber
- **histoFitter**: a module devoted to fit dEdx histograms produced by **histoMaker**. The input file is "HistoFile_Run_" + $RunNumber that have to be copied in this working directory. The fitted histograms are stored in the same input file. MPV, nEntris and chi2(reduced) maps are produced as well per layer-etaModule and saved in the same input file.  

## Usage
Starting from the pixelmoduleEq/ directory:

### histoMaker
```
cd histoMaker/
```
### histoFitter
```
cd histoFitter/
```



