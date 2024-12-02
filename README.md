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
Starting from the `pixelmoduleEq/` directory:

### histoMaker
```
cd histoMaker/
```
You will need to chage the name of the .root file that you want to read in `line 95` of the file `pixelClusterNtuple`.cxx
``` 
  vector<string> fileName = {"user.dario.41520702._000001.pixelClusterNtuple.root"};
```
Then compile the program and run it
```
make
./pixelClusterNtuple
```
### histoFitter
```
cd histoFitter/
```
You will need to change the input file name at line 164 of the file `histoFitter.cxx`
```  
string fileName = "HistoFile_Run_" + to_string(run_num) + ".root";
```
Then compile the program and run it
```
make
./histoFitter
```

# Access to Dario's datasets

## Form lxplus 
```
setupATLAS
$ Setup the GRID credentials
voms-proxy-init -voms atlas
$ Setup rucio
lsetup rucio
$ Download the desired datasets with rucio get 
rucio get <user>::<scope>_dataSet_name
$ Example of download
rucio get user.dario:user.dario.data15_13TeV.00276262.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta87.v00_pixelClusterNtuple.root
```

## From a machine of the Genova cluster


