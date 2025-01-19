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
  auto nEntries = new vector<vector<double>>();  // Number of clusters used to find the mpv of each slice
  auto mpv = new vector<vector<double>>();       // mpv of each etaModule slice
  auto mpv_error = new vector<vector<double>>(); // mpv error of each etaModule slice  
  auto SF = new vector<vector<double>>();        //Scale factor of each etaModule slice
  auto SF_error = new vector<vector<double>>();        //Scale factor error of each etaModule slice

  // Set branch addresses
    tree->SetBranchAddress("runNumber", &runNumber);
    tree->SetBranchAddress("bec", &bec);
    tree->SetBranchAddress("layerID", &layerID);
    tree->SetBranchAddress("etaM", &etaM);
    tree->SetBranchAddress("nEntries", &nEntries);
    tree->SetBranchAddress("mpv", &mpv);
    tree->SetBranchAddress("mpv_error", &mpv_error);
    tree->SetBranchAddress("SF", &SF);
    tree->SetBranchAddress("SF_error", &SF_error);
    
  // Loop over all entries in the TTree
  Long64_t nEntries_tree = tree->GetEntries();
  cout << "Reading " << nEntries_tree << " entries from the TTree:\n" << endl;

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

      std::cout << "    nEntries: ";
      for (float nEntries : nEntries->at(j)) {
	std::cout << nEntries << " ";
      }
      std::cout << std::endl;

      std::cout << "    mpv: ";
      for (float MPV : mpv->at(j)) {
	std::cout << MPV << " ";
      }
      std::cout << std::endl;

      std::cout << "    mpv_error: ";
      for (float MPV_error : mpv_error->at(j)) {
	std::cout << MPV_error << " ";
      }
      std::cout << std::endl;
      

      std::cout << "    SF: ";
      for (float sf : SF->at(j)) {
	std::cout << sf << " ";
      }
      std::cout << std::endl;

      std::cout << "    SF_error: ";
      for (float sf_error : SF_error->at(j)) {
	std::cout << sf_error << " ";
      }
      std::cout << std::endl;

    }
  }


  // Close the file
  file->Close();

  return 0;
}
