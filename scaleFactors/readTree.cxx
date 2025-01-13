#include <iostream>
#include <string>
#include "TFile.h"
#include "TTree.h"

using namespace std;

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "One argument is needed! A root file with dEdx infos must be passed." << std::endl;
    return 1;
  }
  
  // Open the ROOT file containing the TTree
  string fileName = argv[1];
  TFile *file = TFile::Open(fileName.c_str(), "READ");
  if (!file || file->IsZombie()) {
    cerr << "Error: Could not open file " << fileName << endl;
    return 1;
  }

  // Get the TTree from the file
  TTree *tree = dynamic_cast<TTree*>(file->Get("SFs_TTree"));
  if (!tree) {
    cerr << "Error: Could not find TTree 'SFs_TTree' in file " << fileName << endl;
    file->Close();
    return 1;
  }

  // Variables to hold the TTree branches
  int runNumber; 
  auto bec = new vector<int>();
  auto layerID = new vector<int>();
  auto etaM = new vector<vector<double>>();
  auto SF = new vector<vector<double>>();

  // Set branch addresses
  tree->SetBranchAddress("runNumber", &runNumber);
  tree->SetBranchAddress("bec", &bec);
  tree->SetBranchAddress("layerID", &layerID);
  tree->SetBranchAddress("etaM", &etaM);
  tree->SetBranchAddress("SF", &SF);

  // Loop over all entries in the TTree
  Long64_t nEntries = tree->GetEntries();
  cout << "Reading " << nEntries << " entries from the TTree:\n" << endl;

  for (int i = 0; i < tree->GetEntries(); ++i) {
    tree->GetEntry(i);
    std::cout << "Run Number: " << runNumber << std::endl;

    for (size_t j = 0; j < layerID->size(); ++j) {
      std::cout << "  Layer ID: " << layerID->at(j) 
		<< ", BEC: " << bec->at(j) << std::endl;
      
      std::cout << "    etaM: ";
      for (float eta : etaM->at(j)) {
	std::cout << eta << " ";
      }
      std::cout << std::endl;

      std::cout << "    SF: ";
      for (float sf : SF->at(j)) {
	std::cout << sf << " ";
      }
      std::cout << std::endl;

    }
  }


  // Close the file
  file->Close();

  return 0;
}
