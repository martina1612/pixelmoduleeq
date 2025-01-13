//Standard c++ libraries
#include <string>
#include <cmath>
#include <fstream>
#include <numeric> // for std::iota
#include <filesystem>
#include <regex>

//ROOT libraries
#include "TROOT.h"
#include "TSystem.h"
#include "TFile.h"
#include "TChain.h"
#include "TTree.h"
#include "TMath.h"
#include "TH1D.h"
#include "TLorentzVector.h"
#include "TH2F.h"
#include "TF1.h"
#include <TKey.h>
#include <TObject.h>
#include "TCanvas.h"
#include "TApplication.h"
#include "TDirectory.h"
#include "TMath.h"

//Class of the TTree
#include "pixelClusterNtuple.h"
#include "Atlas_style.h"

using namespace std;

namespace detGeo{
  // IBL: bec=0; layer=0; etaM=[-10,9] {Planars=[-6,5] & 3D=[6,9;-10,7]}; phiM=[0,13]
  // B-layer: bec=0; layer=1; etaM=[-6,6]; phiM=[0,21]
  // Layer-1: bec=0; layer=2; etaM=[-6,6]; phiM=[0,37]
  // Layer-2: bec=0; layer=3; etaM=[-6,6]; phiM=[0,51]
  // EC_C: bec=-2 & EC_A: bec=+2
     //D1: layer=0; etaM=0; phiM=[0,47]
     //D2: layer=1; etaM=0; phiM=[0,47]
     //D3: layer=2; etaM=0; phiM=[0,47]
  

  //Define barrel variable 
  int isBarrel = 0;
  int isECC = -2;
  int isECA = +2; 
  //Define layer variables
  int isIBL = 0;
  int isBlayer = 1;
  int isLayer1 = 2;
  int isLayer2 = 3;
  int isD1 = 0;
  int isD2 = 1;
  int isD3 = 2; 
  // Define eta module variables
  vector<int> IBL_etaM(20);
  vector<int> Blayer_etaM(13);
  vector<int> Layer1_etaM(13);
  vector<int> Layer2_etaM(13);
  vector<int> EC_etaM(1);
  // Define phi module variables
  vector<int> IBL_phiM(14);
  vector<int> Blayer_phiM(22);
  vector<int> Layer1_phiM(38);
  vector<int> Layer2_phiM(52);
  vector<int> EC_phiM(48);
}


int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "One argument is needed! A root file with dEdx infos must be passed." << std::endl;
    return 1;
  } 

  /*******************************************************************************/
  // 0) Setup utils
  
  TApplication app(0,NULL,NULL);

  // Filling etaM & phiM vectors with the detector values
  // Eta modules
  iota(detGeo::IBL_etaM.begin(),detGeo::IBL_etaM.end(), -10);
  iota(detGeo::Blayer_etaM.begin(),detGeo::Blayer_etaM.end(), -6);
  iota(detGeo::Layer1_etaM.begin(),detGeo::Layer1_etaM.end(), -6);
  iota(detGeo::Layer2_etaM.begin(),detGeo::Layer2_etaM.end(), -6);
  iota(detGeo::EC_etaM.begin(),detGeo::EC_etaM.end(), 0);
  // Phi modules
  iota(detGeo::IBL_phiM.begin(),detGeo::IBL_phiM.end(), 0);
  iota(detGeo::Blayer_phiM.begin(),detGeo::Blayer_phiM.end(), 0);
  iota(detGeo::Layer1_phiM.begin(),detGeo::Layer1_phiM.end(), 0);
  iota(detGeo::Layer2_phiM.begin(),detGeo::Layer2_phiM.end(), 0);
  iota(detGeo::EC_phiM.begin(),detGeo::EC_phiM.end(), 0);

  // Mapping etaM per layer in a map
  map<string, vector<int>*> m_etaM;
  m_etaM["IBL"]        = &detGeo::IBL_etaM;
  m_etaM["B_Layer"]    = &detGeo::Blayer_etaM;
  m_etaM["Layer_1"]    = &detGeo::Layer1_etaM;
  m_etaM["Layer_2"]    = &detGeo::Layer2_etaM;
  m_etaM["EndCapC_D1"] = &detGeo::EC_etaM;
  m_etaM["EndCapC_D2"] = &detGeo::EC_etaM;
  m_etaM["EndCapC_D3"] = &detGeo::EC_etaM;
  m_etaM["EndCapA_D1"] = &detGeo::EC_etaM;
  m_etaM["EndCapA_D2"] = &detGeo::EC_etaM;
  m_etaM["EndCapA_D3"] = &detGeo::EC_etaM;

  // Mapping bec per layer in a map
  map<string,int> m_bec;
  m_bec["IBL"]        = detGeo::isBarrel;
  m_bec["B_Layer"]    = detGeo::isBarrel;
  m_bec["Layer_1"]    = detGeo::isBarrel;
  m_bec["Layer_2"]    = detGeo::isBarrel;
  m_bec["EndCapC_D1"] = detGeo::isECC;
  m_bec["EndCapC_D2"] = detGeo::isECC;
  m_bec["EndCapC_D3"] = detGeo::isECC;
  m_bec["EndCapA_D1"] = detGeo::isECA;
  m_bec["EndCapA_D2"] = detGeo::isECA;
  m_bec["EndCapA_D3"] = detGeo::isECA;

  // Mapping layer variables in a map
  map<string,int> m_layerID;
  m_layerID["IBL"]        = detGeo::isIBL;
  m_layerID["B_Layer"]    = detGeo::isBlayer;
  m_layerID["Layer_1"]    = detGeo::isLayer1;
  m_layerID["Layer_2"]    = detGeo::isLayer2;
  m_layerID["EndCapC_D1"] = detGeo::isD1;
  m_layerID["EndCapC_D2"] = detGeo::isD2;
  m_layerID["EndCapC_D3"] = detGeo::isD3;
  m_layerID["EndCapA_D1"] = detGeo::isD1;
  m_layerID["EndCapA_D2"] = detGeo::isD2;
  m_layerID["EndCapA_D3"] = detGeo::isD3;


  /*******************************************************************************/
  // 1) Open the files with the dEdx MPV
  
  // Set path to t0 dataset
  int t0_runNum = 298687;
<<<<<<< HEAD
  string t0_DirPath = "/home/sravera/dEdxEqualization/data_t0/";
=======
  string t0_DirPath = "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data16_RootFiles/";
>>>>>>> 0ac52b5507b6c63a6aedbab7f18d1947ef347756
  string t0_fileName = t0_DirPath + "HistoFile_t0_Run_" + to_string(t0_runNum) +".root" ;
  string s0_fileName = argv[1]; 

  // Open the root files with the dEdx informations
  TFile *t0_file = TFile::Open(t0_fileName.c_str()); // t0 dataset
  TFile *s0_file = TFile::Open(s0_fileName.c_str()); // dataset to compute SF for

  /*******************************************************************************/
  // 2) Open the dEdx MPV maps and compute the SFs and save them in a TTree

  
  string mpvMap_name = "Slice_mpv_map_";

  // List of detector layer to be read from the histo root file
  // Layers to compute the SF for
  vector<string> v_layer = {"IBL", "B_Layer", "Layer_1", "EndCapC_D1", "EndCapC_D2", "EndCapC_D3", "EndCapA_D1", "EndCapA_D2", "EndCapA_D3"};

  // Open or create the ROOT file
  TFile *file = TFile::Open("data16.root", "UPDATE");
  if (!file || file->IsZombie()) {
    cerr << "Error: Could not open or create the file events.root." << endl;
    return 1;
  }

  // Check if the TTree exists
  TTree *tree = dynamic_cast<TTree*>(file->Get("SFs_TTree"));
  bool treeExists = (tree != nullptr);
  
  // Define variables for the TTree
  int runNumber;
  auto bec = new vector<int>();
  auto layerID = new vector<int>();
  auto etaM = new vector<vector<double>>();
  auto SF = new vector<vector<double>>();


  // If the tree exists, set its branches for writing
  if (treeExists) {
    tree->SetBranchAddress("runNumber", &runNumber);
    tree->SetBranchAddress("bec", &bec);
    tree->SetBranchAddress("layerID", &layerID);
    tree->SetBranchAddress("etaM", &etaM);
    tree->SetBranchAddress("SF", &SF);
    cout << "TTree already exists. New entries will be added." << endl;
  } else {
    // Create a new TTree
    tree = new TTree("SFs_TTree", "Tree with scale factors per Run, Layer, etaModule");
    tree->Branch("runNumber", &runNumber, "runNumber/I");
    tree->Branch("bec", &bec);
    tree->Branch("layerID", &layerID);
    tree->Branch("etaM", &etaM);
    tree->Branch("SF", &SF);
    cout << "TTree does not exist. A new TTree has been created." << endl;
  }
  
  // Filling the TTree

  // Getting run number
  regex run_regex("Run_(\\d+)");
  smatch match;
  if (regex_search(s0_fileName, match, run_regex)) {
    string run_number = match[1];
    runNumber = stoi(run_number);
  } else {
    cerr << "Run number not found in the input file name!" << endl;
    s0_file->Close();
    file->Close();
    return 1;
  }

  // Loop over mpv TH2 maps
  for (const string& layer : v_layer) {
    string histo_name = mpvMap_name + layer ;

    // Get t0 histogram
    t0_file->cd();
    gDirectory->cd("Maps_2D_plot_etaModules_slice");
    
    TH2D* histo_t0 = (TH2D*)(gDirectory->Get(histo_name.c_str()));
    if (!histo_t0) {
      std::cerr << "Error: Histogram not found or not a TH2D." << std::endl;
      t0_file->Close();
      return 1;
    }

    // Get histogram to scale
    s0_file->cd();
    gDirectory->cd("Maps_2D_plot_etaModules_slice");
    
    TH2D* histo_s0 = (TH2D*)(gDirectory->Get(histo_name.c_str()));
    if (!histo_s0) {
      std::cerr << "Error: Histogram not found or not a TH2D." << std::endl;
      s0_file->Close();
      return 1;
    }

    // Compute the scale factors and save them in a TH2
    string sf_h_name = "sf_etaSlice_" + layer; 
    TH2F* histo_sf = (TH2F*)histo_t0->Clone(sf_h_name.c_str());

    // Filling bec and layerID info
    bec->push_back(m_bec[layer]);
    layerID->push_back( m_layerID[layer]);

    vector<double> etaM_layer ;
    vector<double> SF_layer; 
    for (int n=1; n<histo_sf->GetNbinsX()+1; n++){
      double t0_mpv = histo_t0->GetBinContent(n,1);
      double s0_mpv = histo_s0->GetBinContent(n,1);

      etaM_layer.push_back(histo_t0->GetXaxis()->GetBinCenter(n));

      // Check that the dEdx TH1 has been fitted
      // Note that MPV is set to -1 if the number of hits is very low and the TH1 is not fitted      
      
      if(t0_mpv != -1 && s0_mpv != -1){
	double sf = t0_mpv / s0_mpv; // Calculate the scale factor
	histo_sf->SetBinContent(n,1,sf);
	SF_layer.push_back(sf); 
      } else {
	double sf = -1; // Set the SF to -1 if the dEdx has not been fitted due to low number of entries
	histo_sf->SetBinContent(n,1,sf);
	SF_layer.push_back(sf); 
      }
   
    }

    etaM->push_back(etaM_layer);
    SF->push_back(SF_layer);

  }

  
  // Filling the TTree
  tree->Fill();
      
  
  file->cd();
  tree->Write();
  file->Close();
  
  delete file; 
  
  return 0; 

}
