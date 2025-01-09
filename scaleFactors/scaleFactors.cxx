//Standard c++ libraries
#include <string>
#include <cmath>
#include <fstream>
#include <numeric> // for std::iota
#include <filesystem>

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
  // 1) Open the files with the dEdx MPV
  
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

  // Set path to t0 dataset
  int t0_runNum = 298687;
  string t0_DirPath = "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data16_RootFiles/";
  string t0_fileName = t0_DirPath + "HistoFile_Run_" + to_string(t0_runNum) +".root" ;
  string s0_fileName = argv[1]; 

  // Open the root files with the dEdx informations
  TFile *t0_file = TFile::Open(t0_fileName.c_str()); // t0 dataset
  TFile *s0_file = TFile::Open(s0_fileName.c_str()); // dataset to compute SF for

  /*******************************************************************************/
  // 1) Open the dEdx MPV maps and compute the SFs

  string mpvMap_name = "Slice_mpv_map_";

  // List of detector layer to be read from the histo root file
  vector<string> v_layer = {"IBL", "B_Layer", "Layer_1", "Layer_2", "EndCapC_D1", "EndCapC_D2", "EndCapC_D3", "EndCapA_D1", "EndCapA_D2", "EndCapA_D3"};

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

    
    for (int n=1; n<histo_sf->GetNbinsX()+1; n++){
      double t0_mpv = histo_t0->GetBinContent(n,1);
      double s0_mpv = histo_s0->GetBinContent(n,1);
      if(t0_mpv != -1 && s0_mpv != -1){
	double sf = t0_mpv / s0_mpv;
	histo_sf->SetBinContent(n,1,sf);  
      } else {
	histo_sf->SetBinContent(n,1,-1);  
      }      
    }

    histo_sf->Draw("colz text90");
    app.Run(true);

  }

  
  
  return 0; 
}
