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

namespace t0_correction{
  map<string, double> m_t0_factors; 
}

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
  // t0 correction factors
  t0_correction::m_t0_factors["IBL"]        = 1;
  t0_correction::m_t0_factors["B_Layer"]    = 1;
  t0_correction::m_t0_factors["Layer_1"]    = 1;
  t0_correction::m_t0_factors["Layer_2"]    = 1;
  t0_correction::m_t0_factors["EndCapC_D1"] = 1;
  t0_correction::m_t0_factors["EndCapC_D2"] = 1;
  t0_correction::m_t0_factors["EndCapC_D3"] = 1;
  t0_correction::m_t0_factors["EndCapA_D1"] = 1;
  t0_correction::m_t0_factors["EndCapA_D2"] = 1;
  t0_correction::m_t0_factors["EndCapA_D3"] = 1;
 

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
  int t0_runNum = 298609;
  string t0_DirPath = "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/pixelmoduleeq/fileMaker/";
  string t0_fileName = t0_DirPath + "HistoFile_Run_" + to_string(t0_runNum) +".root" ;
  string s0_fileName = argv[1]; 

  // Open the root files with the dEdx informations
  TFile *t0_file = TFile::Open(t0_fileName.c_str()); // t0 dataset
  TFile *s0_file = TFile::Open(s0_fileName.c_str()); // dataset to compute SF for

  /*******************************************************************************/
  // 2) Open the dEdx MPV maps and compute the SFs and save them in a TTree

  // List of detector layer to be read from the histo root file
  // Layers to compute the SF for
  vector<string> v_layer = {"IBL", "B_Layer", "Layer_1", "Layer_2", "EndCapC_D1", "EndCapC_D2", "EndCapC_D3", "EndCapA_D1", "EndCapA_D2", "EndCapA_D3"};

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
  auto nEntries = new vector<vector<double>>();  // Number of clusters used to find the mpv of each slice
  auto mpv = new vector<vector<double>>();       // mpv of each etaModule slice
  auto mpv_error = new vector<vector<double>>(); // mpv error of each etaModule slice  
  auto SF = new vector<vector<double>>();        //Scale factor of each etaModule slice
  auto SF_error = new vector<vector<double>>();        //Scale factor error of each etaModule slice


  // If the tree exists, set its branches for writing
  if (treeExists) {
    tree->SetBranchAddress("runNumber", &runNumber);
    tree->SetBranchAddress("bec", &bec);
    tree->SetBranchAddress("layerID", &layerID);
    tree->SetBranchAddress("etaM", &etaM);
    tree->SetBranchAddress("nEntries", &nEntries);
    tree->SetBranchAddress("mpv", &mpv);
    tree->SetBranchAddress("mpv_error", &mpv_error);
    tree->SetBranchAddress("SF", &SF);
    tree->SetBranchAddress("SF_error", &SF_error);
    cout << "TTree already exists. New entries will be added." << endl;
  } else {
    // Create a new TTree
    tree = new TTree("SFs_TTree", "Tree with scale factors per Run, Layer, etaModule");
    tree->Branch("runNumber", &runNumber, "runNumber/I");
    tree->Branch("bec", &bec);
    tree->Branch("layerID", &layerID);
    tree->Branch("etaM", &etaM);
    tree->Branch("nEntries", &nEntries);
    tree->Branch("mpv", &mpv);
    tree->Branch("mpv_error", &mpv_error);
    tree->Branch("SF", &SF);
    tree->Branch("SF_error", &SF_error);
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

  string mpvMap_name = "Slice_mpv_map_";
  string nEntriesMap_name = "Slice_Nentries_map_";
  
  // Loop over mpv TH2 maps
  for (const string& layer : v_layer) {
    string histo_name_mpv = mpvMap_name + layer ;
    string histo_name_nEntries = mpvMap_name + layer ;

    // Get t0 histogram
    t0_file->cd();
    gDirectory->cd("Maps_2D_plot_etaModules_slice");
    
    TH2D* histo_t0 = (TH2D*)(gDirectory->Get(histo_name_mpv.c_str()));
    if (!histo_t0) {
      std::cerr << "Error: Histogram MPV not found or not a TH2D." << std::endl;
      t0_file->Close();
      return 1;
    }

    // Get histogram to scale
    s0_file->cd();
    gDirectory->cd("Maps_2D_plot_etaModules_slice");
    
    TH2D* histo_s0 = (TH2D*)(gDirectory->Get(histo_name_mpv.c_str()));
    if (!histo_s0) {
      std::cerr << "Error: Histogram not found or not a TH2D." << std::endl;
      s0_file->Close();
      return 1;
    }

    TH2D* histo_nEntries = (TH2D*)(gDirectory->Get(histo_name_nEntries.c_str()));
    if (!histo_t0) {
      std::cerr << "Error: Histogram nEntries not found or not a TH2D." << std::endl;
      t0_file->Close();
      return 1;
    }

    // Compute the scale factors and save them in a TH2
    string sf_h_name = "sf_etaSlice_" + layer; 
    TH2F* histo_sf = (TH2F*)histo_t0->Clone(sf_h_name.c_str());

    // Filling bec and layerID info
    bec->push_back(m_bec[layer]);
    layerID->push_back( m_layerID[layer]);

    vector<double> etaM_layer ;
    vector<double> mpv_layer ;
    vector<double> mpv_error_layer ;
    vector<double> nEntries_layer ;
    vector<double> SF_layer;
    vector<double> SF_error_layer;
    
    for (int n=1; n<histo_sf->GetNbinsX()+1; n++){
      double t0_mpv = histo_t0->GetBinContent(n,1);
      double s0_mpv = histo_s0->GetBinContent(n,1);
      double s0_nEntries = histo_nEntries->GetBinContent(n,1);
      int etaM_value = histo_t0->GetXaxis()->GetBinCenter(n);

      // Check that the dEdx TH1 has been fitted
      // Note that MPV is set to -1 if the number of hits is very low and the TH1 is not fitted

      // Getting outliers TH1D at t0 to compute SF error
      t0_file->cd(); 
      gDirectory->cd("/Maps_2D_plot_etaModules_slice");
      string hist_etaM_outliers_name = "Slice_mpv_spread_map_" + layer;

      TH2D* histo_t0_outiers = (TH2D*)(gDirectory->Get(hist_etaM_outliers_name.c_str()));
      if (!histo_t0_outiers) {
	std::cerr << "Error: Histogram not found or not a TH2D." << std::endl;
	t0_file->Close();
	return 1;
      }
    
      s0_file->cd();
      gDirectory->cd("/Maps_2D_plot_etaModules_slice");

      TH2D* histo_s0_outiers = (TH2D*)(gDirectory->Get(hist_etaM_outliers_name.c_str()));
      if (!histo_s0_outiers) {
	std::cerr << "Error: Histogram not found or not a TH2D." << std::endl;
	s0_file->Close();
	return 1;
      }

      // Getting the error on the mpv
      double t0_mpv_error = histo_t0_outiers->GetBinContent(n,1);
      double s0_mpv_error = histo_s0_outiers->GetBinContent(n,1);
      
      if(t0_mpv != -1 && s0_mpv != -1){
	double sf = t0_mpv / s0_mpv; // Calculate the scale factor
	double sf_error = sqrt(pow((t0_mpv_error/t0_mpv),2) + pow((s0_mpv_error/s0_mpv),2)) * sf;
	sf = sf * t0_correction::m_t0_factors[layer.c_str()]; 
	SF_layer.push_back(sf);
	SF_error_layer.push_back(sf_error); 
      } else {
	double sf = -1; // Set the SF to -1 if the dEdx has not been fitted due to low number of entries
	double sf_error = -1; 
	SF_layer.push_back(sf);
	SF_error_layer.push_back(sf_error); 
      }
      
      // Filling the Tree with etaM, nEntries, mpv and mpv error 
      etaM_layer.push_back(etaM_value);
      mpv_layer.push_back(s0_mpv);
      mpv_error_layer.push_back(s0_mpv_error);
      nEntries_layer.push_back(s0_nEntries); 
      
      
    } // End of loop over etaModule slices    

    // Filling the TTree
    etaM->push_back(etaM_layer);
    nEntries->push_back(nEntries_layer);
    mpv->push_back(mpv_layer);
    mpv_error->push_back(mpv_error_layer);
    SF_error->push_back(SF_error_layer);
    SF->push_back(SF_layer);

  } // End of loop over detector layers

  
  // Filling the TTree
  tree->Fill();
      
  
  file->cd();
  tree->Write();
  file->Close();
  
  delete file; 
  
  return 0; 

}
