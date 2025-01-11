#include <iostream>
#include <string>
#include "TFile.h"
#include "TTree.h"

using namespace std;

int main() {
    // Open the ROOT file containing the TTree
    string fileName = "events.root";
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
    int bec;
    int layerID;
    int etaM;
    double SF;

    // Set branch addresses
    tree->SetBranchAddress("runNumber", &runNumber);
    tree->SetBranchAddress("bec", &bec);
    tree->SetBranchAddress("layerID", &layerID);
    tree->SetBranchAddress("etaM", &etaM);
    tree->SetBranchAddress("SF", &SF);

    // Loop over all entries in the TTree
    Long64_t nEntries = tree->GetEntries();
    cout << "Reading " << nEntries << " entries from the TTree:\n" << endl;

    for (Long64_t i = 0; i < nEntries; ++i) {
        tree->GetEntry(i); // Load the current entry into memory

        // Print the values
        cout << "Run Number " << runNumber << ": bec=" << bec
             << ", layerID=" << layerID
             << ", etaM=" << etaM
             << ", SF=" << SF << endl;
    }

    // Close the file
    file->Close();

    return 0;
}
