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

### fileMaker
```
cd fileMaker/
It reads the cluster Tree. Makes dEdx histograms. Fit them and look for outliers. Then it produce eta-module-slices TH1 and fit them. 
MPV, RMS, Chi2R and the number of entries of each TH1D per eta-module-slice are stored in a root file in TH2 maps. 

make
The code takes one argument
./pixelClusterNtuple <path_to_dataset>

### histoMaker
```
cd histoMaker/
```
You will need to chage the name of the .root file that you want to read in `line 95` of the file `pixelClusterNtuple`.cxx. You can add multiple file in a std::vector if you want to merge more files to increase the statistics. 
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
Log via ssh to an lxplus machine, please include the possibility of using a GUI, like 
```
ssh -Y sravera@lxplus.cern.ch
```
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
Log via ssh to an ATLAS machine of the cluster, like `atlasui04`, please include the possibility of using a GUI, like 
```
ssh -YJ sravera@linuxge.ge.infn.it sravera@atlasui04.ge.infn.it
```
```
$ Setup the environment
export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
export ATLAS97=/cvmfs/sft.cern.ch/lcg/views/LCG_97/x86_64-centos7-gcc8-opt/
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH/project/gruppo1/atlas_gen/lboccardo/pythia8308/lib:
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH/mnt/project_mnt/atlas/atlas_gen_fs/lboccardo/MG5_aMC_v3_4_1/HEPTools/lhapdf6_py3//lib:

export LD_LIBRARY_PATH=$LD_LIBRARY_PATH/cvmfs/sft.cern.ch/lcg/releases/LCG_97/HepMC/2.06.10/x86_64-centos7-gcc8-opt/lib
export CERN_USER=your_cernAccount_username
export RUCIO_ACCOUNT=your_cernAccount_username

alias setupATLAS='source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh'
alias setupATLAS97='source ${ATLAS97}/setup.sh'
alias setupROOT='lsetup "root 6.26.08-x86_64-centos7-gcc11-opt"'
alias shower='source ${HOME}/setenvlxplus.sh'

$ Setup ATLAS, root and rucio 
setupATLAS
lsetup "root 6.30.02-x86_64-centos7-gcc11-opt"
voms-proxy-init -voms atlas
lsetup rucio 

$ Create soft links, using rucio, to the datasets that are storedin the INFN-GENOVA_LOCALGROUPDISK

You can list the dataset that you're interested in

rucio ls <scope>:<datasetaname>

Example: rucio ls user.dario:user.dario*data16*DAOD*.root
Then you can chose the <datasetname> that you want to access via the soft link

mkdir <datasetname>
cd <datasetname>
rucio list-file-replicas --rse INFN-GENOVA_LOCALGROUPDISK --link /atlaslocalgroupdisk/:/mnt/project_mnt/atlas/atlaslocalgroupdisk_fs/ <scope>:<datasetname>

$ Example 
mkdir low_mu_data17
cd low_mu_data17
rucio list-file-replicas --rse INFN-GENOVA_LOCALGROUPDISK --link /atlaslocalgroupdisk/:/mnt/project_mnt/atlas/atlaslocalgroupdisk_fs/ user.dario:user.dario.data17_13TeV.00328393.physics_Main.merge.DAOD_IDTIDE.r14137_p5426_gta87.v00_pixelClusterNtuple.root

```

