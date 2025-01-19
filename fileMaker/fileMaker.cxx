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
#include "fitClass.h"
#include "Atlas_style.h"

using namespace std;

namespace fs = std::filesystem; //alias 

namespace cuts{
  float pt_cut = 1000; // Select only tracks with pt higher that pt_cut (Expressed in MeV)
  float d0_cut = 1.5;  // Select only tracks with |d0| < 1.5 mm  
}

namespace fitPar{
  string fitFunType = "landau";
  // Minimum number of entries in the dEdx TH1 to perform the fit 
  int minN_entries = 100; 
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
    std::cerr << "At least one argument is needed! Datasets names must be passed as an argument." << std::endl;
    return 1;
  } 

  /*******************************************************************************/
  // 1) Create TH1D per each eta_module from "Dario's" nTuples
  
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

  //Number of bins for the dEdx Histogram
  int binsdEdx = 256; // 2^8 Bins, so we will have no problems when rebinning, if needed

  // Limits for the dEdx Histogram
  float XmindEdx = 0;
  float XmaxdEdx = 9;

    // Decleare the object of the pixelClusterNtuple class
  vector<string> fileName ;
  vector<string> datasets;
  string dataset_name = argv[1];
  
  for (int i = 1; i < argc; ++i) {
    datasets.push_back(argv[i]);
    }
  
  for (const auto& directoryPath : datasets) {
    
    // Check that the directory exist 
    if (!fs::exists(directoryPath) || !fs::is_directory(directoryPath)) {
      cout << "Dataset " << directoryPath << " not found" << endl; 
      continue;
    }
      
    // Iterate the file inside the dataset
    for (const auto& entry : fs::directory_iterator(directoryPath)) {
      if (entry.is_regular_file()) { // Check that it is a regular file 
	string file =  entry.path().string();
	fileName.push_back(file); 
      }
    }
  }
  
  TTree *PixelTree = nullptr;  
  pixelClusterNtuple t(PixelTree,fileName);
  
  //Getting the number of entries in the Tree
  Long64_t n_entries = t.fChain->GetEntriesFast();

  // Reading variables from the three
  int                    run_number;
  vector<float>         *v_track_d0;
  vector<float>         *v_track_pt;
  vector<vector<int>>   *v_clu_on_trk_bec;
  vector<vector<int>>   *v_clu_on_trk_layer;
  vector<vector<int>>   *v_clu_on_trk_etaM;
  vector<vector<int>>   *v_clu_on_trk_phiM;
  vector<vector<float>> *v_clu_on_trk_dEdx;

  // Reading run number from the dataset name
  regex run_regex("\\.(\\d{8})\\.");
  smatch match;
  string runNumber_fromPath; 


  if (regex_search(dataset_name, match, run_regex)) {
    runNumber_fromPath = match[1];
  } else { 
    cout << "******************************************************************" << endl; 
    cerr << "Not able to extract run number from the dataset name" << endl; 
    cout << "******************************************************************" << endl; 
    exit(EXIT_FAILURE);
  }

  cout << "******************************************************************" << endl; 
  cout << "Analyzing ATLAS Run: " << runNumber_fromPath << endl; 
  cout << "******************************************************************" << endl; 

  // Getting run number from the cluster Tree
  t.fChain->GetEntry(1);
  run_number =  t.runNumber;

  // Check that the dataset is not empty
  // If the dataset is empty the code will pick up a random run number from the cluster TTree
  // So we can compare this number with the run number we got from the dataset name
  // If the two numbers are different, the code will skip this dataset
  
  string run_number_full = "00"+to_string(run_number); 

  
  if(run_number_full == runNumber_fromPath){
    cout << "******************************************************************" << endl; 
    cout << "The given dataset is not empty, preparing to read the cluster dEdx TTree" << endl; 
    cout << "******************************************************************" << endl; 
  } else {
    cout << "******************************************************************" << endl; 
    cerr << " The given dataset is empty: skipping" << endl; 
    cout << "******************************************************************" << endl; 
    exit(EXIT_FAILURE);
  }
  
   

  //Create output file .root
  string file_name = "HistoFile_Run_" + to_string(run_number)+".root"; 
  TFile *histoFile = new TFile(file_name.c_str(),"RECREATE");

  //Create directories for module level histograms
  TDirectory *dir_mod = histoFile->mkdir("Eta_Phi_Modules");
  TDirectory *dir_mod_IBL = dir_mod->mkdir("IBL");
  TDirectory *dir_mod_BLayer = dir_mod->mkdir("B_Layer");
  TDirectory *dir_mod_Layer1 = dir_mod->mkdir("Layer_1");
  TDirectory *dir_mod_Layer2 = dir_mod->mkdir("Layer_2");
  TDirectory *dir_mod_ECC_D1 = dir_mod->mkdir("EndCapC_D1");
  TDirectory *dir_mod_ECC_D2 = dir_mod->mkdir("EndCapC_D2");
  TDirectory *dir_mod_ECC_D3 = dir_mod->mkdir("EndCapC_D3");
  TDirectory *dir_mod_ECA_D1 = dir_mod->mkdir("EndCapA_D1");
  TDirectory *dir_mod_ECA_D2 = dir_mod->mkdir("EndCapA_D2");
  TDirectory *dir_mod_ECA_D3 = dir_mod->mkdir("EndCapA_D3");

  //Create directories for Eta module slice histograms
  gDirectory->mkdir("Eta_Modules_Slice");
  gDirectory->cd("/Eta_Modules_Slice");
  gDirectory->mkdir("IBL");
  gDirectory->mkdir("B_Layer");
  gDirectory->mkdir("Layer_1");
  gDirectory->mkdir("Layer_2");
  gDirectory->mkdir("EndCapC_D1");
  gDirectory->mkdir("EndCapC_D2");
  gDirectory->mkdir("EndCapC_D3");
  gDirectory->mkdir("EndCapA_D1");
  gDirectory->mkdir("EndCapA_D2");
  gDirectory->mkdir("EndCapA_D3");
  gDirectory->cd("/"); 
  
  /**************** IBL ****************/
  // Decleare histograms for B-layer
  vector<vector<TH1F*>> h_dEdx_IBL_module(detGeo::IBL_etaM.size(), vector<TH1F*>(detGeo::IBL_phiM.size()));
  vector<TH1F*> h_dEdx_IBL_etaM;
  
  // Modules 
  for(int i=0; i<static_cast<int>(detGeo::IBL_etaM.size()); i++){
    for(int j=0; j<static_cast<int>(detGeo::IBL_phiM.size()); j++){
      string h_name = "IBL_dEdx_etaM_" + to_string(detGeo::IBL_etaM[i]) + "_phiM_" + to_string(detGeo::IBL_phiM[j]);
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_IBL_module[i][j] = h_tmp; 
    }
  }
  
  /************** B-layer **************/
  // Decleare histograms for B-layer
  vector<vector<TH1F*>> h_dEdx_Blayer_module(detGeo::Blayer_etaM.size(), vector<TH1F*>(detGeo::Blayer_phiM.size()));
  vector<TH1F*> h_dEdx_Blayer_etaM;

  // Modules 
  for(int i=0; i<static_cast<int>(detGeo::Blayer_etaM.size()); i++){
    for(int j=0; j<static_cast<int>(detGeo::Blayer_phiM.size()); j++){
      string h_name = "B_Layer_dEdx_etaM_" + to_string(detGeo::Blayer_etaM[i]) + "_phiM_" + to_string(detGeo::Blayer_phiM[j]);
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_Blayer_module[i][j] = h_tmp; 
    }
  }

  /************** Layer-1 **************/
  // Decleare histograms for Layer-1
  vector<vector<TH1F*>> h_dEdx_Layer1_module(detGeo::Layer1_etaM.size(), vector<TH1F*>(detGeo::Layer1_phiM.size()));
  vector<TH1F*> h_dEdx_Layer1_etaM;

  // Modules 
  for(int i=0; i<static_cast<int>(detGeo::Layer1_etaM.size()); i++){
    for(int j=0; j<static_cast<int>(detGeo::Layer1_phiM.size()); j++){
      string h_name = "Layer_1_dEdx_etaM_" + to_string(detGeo::Layer1_etaM[i]) + "_phiM_" + to_string(detGeo::Layer1_phiM[j]);
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_Layer1_module[i][j] = h_tmp; 
    }
  }

  /************** Layer-2 **************/
  // Decleare histograms for Layer-2
  vector<vector<TH1F*>> h_dEdx_Layer2_module(detGeo::Layer2_etaM.size(), vector<TH1F*>(detGeo::Layer2_phiM.size()));
  vector<TH1F*> h_dEdx_Layer2_etaM;

  // Modules 
  for(int i=0; i<static_cast<int>(detGeo::Layer2_etaM.size()); i++){
    for(int j=0; j<static_cast<int>(detGeo::Layer2_phiM.size()); j++){
      string h_name = "Layer_2_dEdx_etaM_" + to_string(detGeo::Layer2_etaM[i]) + "_phiM_" + to_string(detGeo::Layer2_phiM[j]);
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_Layer2_module[i][j] = h_tmp; 
    }
  }
  
  /************** ECC  **************/
  // Decleare histograms for ECC D1
  vector<vector<TH1F*>> h_dEdx_ECC_D1_module(detGeo::EC_etaM.size(), vector<TH1F*>(detGeo::EC_phiM.size()));
  vector<TH1F*> h_dEdx_ECC_D1_etaM;
  vector<vector<TH1F*>> h_dEdx_ECC_D2_module(detGeo::EC_etaM.size(), vector<TH1F*>(detGeo::EC_phiM.size()));
  vector<TH1F*> h_dEdx_ECC_D2_etaM;
  vector<vector<TH1F*>> h_dEdx_ECC_D3_module(detGeo::EC_etaM.size(), vector<TH1F*>(detGeo::EC_phiM.size()));
  vector<TH1F*> h_dEdx_ECC_D3_etaM;

  // Modules 
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      // D1
      string h_name_d1 = "EndCapC_D1_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d1 = new TH1F(h_name_d1.c_str(),h_name_d1.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d1->SetName(h_name_d1.c_str());
      h_dEdx_ECC_D1_module[i][j] = h_tmp_d1;
      // D2
      string h_name_d2 = "EndCapC_D2_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d2 = new TH1F(h_name_d2.c_str(),h_name_d2.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d2->SetName(h_name_d2.c_str());
      h_dEdx_ECC_D2_module[i][j] = h_tmp_d2;
      // D3
      string h_name_d3 = "EndCapC_D3_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d3 = new TH1F(h_name_d3.c_str(),h_name_d3.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d3->SetName(h_name_d3.c_str());
      h_dEdx_ECC_D3_module[i][j] = h_tmp_d3; 
    }
  }
  
  /************** ECA  **************/
  // Decleare histograms for ECA D1
  vector<vector<TH1F*>> h_dEdx_ECA_D1_module(detGeo::EC_etaM.size(), vector<TH1F*>(detGeo::EC_phiM.size()));
  vector<TH1F*> h_dEdx_ECA_D1_etaM;
  vector<vector<TH1F*>> h_dEdx_ECA_D2_module(detGeo::EC_etaM.size(), vector<TH1F*>(detGeo::EC_phiM.size()));
  vector<TH1F*> h_dEdx_ECA_D2_etaM;
  vector<vector<TH1F*>> h_dEdx_ECA_D3_module(detGeo::EC_etaM.size(), vector<TH1F*>(detGeo::EC_phiM.size()));
  vector<TH1F*> h_dEdx_ECA_D3_etaM;

  // Modules 
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      // D1
      string h_name_d1 = "EndCapA_D1_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d1 = new TH1F(h_name_d1.c_str(),h_name_d1.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d1->SetName(h_name_d1.c_str());
      h_dEdx_ECA_D1_module[i][j] = h_tmp_d1;
      // D2
      string h_name_d2 = "EndCapA_D2_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d2 = new TH1F(h_name_d2.c_str(),h_name_d2.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d2->SetName(h_name_d2.c_str());
      h_dEdx_ECA_D2_module[i][j] = h_tmp_d2;
      // D3
      string h_name_d3 = "EndCapA_D3_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d3 = new TH1F(h_name_d3.c_str(),h_name_d3.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d3->SetName(h_name_d3.c_str());
      h_dEdx_ECA_D3_module[i][j] = h_tmp_d3; 
    }
  }

  cout << "******************************************************************" << endl; 
  cout << "Filling cluster dEdx histograms per each eta-phi module" << endl; 
  cout << "******************************************************************" << endl; 

  
  // Reading data and filling the Histograms
  for (Long64_t jentry=0; jentry<n_entries;jentry++) {
    t.fChain->GetEntry(jentry);
    Long64_t ientry = t.LoadTree(jentry);
    if (ientry < 0) break;
    
    // Reading variables
    v_track_d0              = t.track_d0;
    v_track_pt              = t.track_pt;
    v_clu_on_trk_layer      = t.clus_on_trk_layer;
    v_clu_on_trk_dEdx       = t.clus_on_trk_dEdx;
    v_clu_on_trk_bec        = t.clus_on_trk_bec; 
    v_clu_on_trk_etaM       = t.clus_on_trk_eta_module;
    v_clu_on_trk_phiM       = t.clus_on_trk_phi_module;

    // Loop over the tracks 
    for(int t=0; t< static_cast<int>((*v_clu_on_trk_dEdx).size());t++){

      // Selecting good tracks base on pt and d0 cuts as defined in namespace cuts
      float track_d0_val = (*v_track_d0)[t];
      float track_pt_val = (*v_track_pt)[t]; 
      if(abs(track_d0_val) < cuts::d0_cut && track_pt_val > cuts::pt_cut) {
      
	// Loop over the clusters
	for(int c=0; c< static_cast<int>((*v_clu_on_trk_dEdx)[t].size());c++){

	  // Controll that dEdx is positive
	  if(static_cast<int>((*v_clu_on_trk_dEdx)[t][c]>=0)){
	    // Define etaM and phiM index to map etaM/phiM into the correct position in the TH1F array 
	    int etaM_index_pix = (*v_clu_on_trk_etaM)[t][c] + 6;
	    int etaM_index_IBL = (*v_clu_on_trk_etaM)[t][c] + 10;
	    int phiM_index = (*v_clu_on_trk_phiM)[t][c];
	    int etaM_index_ec = (*v_clu_on_trk_etaM)[t][c]; 
	    
	    //Selecting IBL clusters
	    if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isIBL){
	      // Filling histograms for the etaM slices
	      h_dEdx_IBL_module[etaM_index_IBL][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }
	
	    //Selecting B-layer clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isBlayer){
	      // Filling histograms for the etaM slices
	      h_dEdx_Blayer_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting Layer1 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isLayer1){
	      // Filling histograms for the etaM slices
	      h_dEdx_Layer1_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting Layer2 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isLayer2){
	      // Filling histograms for the etaM slices
	      h_dEdx_Layer2_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECC D1 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD1){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECC_D1_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECC D2 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD2){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECC_D2_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECC D3 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD3){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECC_D3_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECA D1 clusters
	    if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD1){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECA_D1_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECA D2 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD2){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECA_D2_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECA D3 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD3){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECA_D3_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }
	  }
	}
      }
    }
  }
  
  // Saving dE/dx histograms 

  /***************** IBL ****************/  
  // Moving into the IBL directory - etaM/phiM
  histoFile->cd(); dir_mod->cd(); dir_mod_IBL->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::IBL_etaM.size()); i++){
    string dir_name = "etaM_" + to_string(detGeo::IBL_etaM[i]);
    TDirectory *dir_etaM = dir_mod_IBL->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::IBL_phiM.size()); j++){
      h_dEdx_IBL_module[i][j]->Write(); 
    }
  }
  
  /************** B-layer **************/  
  // Moving into the B-Layer directory - etaM/phiM
  histoFile->cd(); dir_mod->cd(); dir_mod_BLayer->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::Blayer_etaM.size()); i++){
    histoFile->cd(); dir_mod->cd(); dir_mod_BLayer->cd();
    string dir_name = "etaM_" + to_string(detGeo::Blayer_etaM[i]);
    TDirectory *dir_etaM = dir_mod_BLayer->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::Blayer_phiM.size()); j++){
      h_dEdx_Blayer_module[i][j]->Write(); 
    }
  }

  /************** Layer-1 **************/
  // Moving into the Layer-1 directory - etaM/phiM
  histoFile->cd(); dir_mod->cd(); dir_mod_Layer1->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::Layer1_etaM.size()); i++){
    histoFile->cd(); dir_mod->cd(); dir_mod_Layer1->cd();
    string dir_name = "etaM_" + to_string(detGeo::Layer1_etaM[i]);
    TDirectory *dir_etaM = dir_mod_Layer1->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::Layer1_phiM.size()); j++){
      h_dEdx_Layer1_module[i][j]->Write(); 
    }
  }

  /************** Layer-2 **************/
  // Moving into the Layer-2 directory - etaM/phiM
  histoFile->cd(); dir_mod->cd(); dir_mod_Layer2->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::Layer2_etaM.size()); i++){
    histoFile->cd(); dir_mod->cd(); dir_mod_Layer2->cd();
    string dir_name = "etaM_" + to_string(detGeo::Layer2_etaM[i]);
    TDirectory *dir_etaM = dir_mod_Layer2->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::Layer2_phiM.size()); j++){
      h_dEdx_Layer2_module[i][j]->Write(); 
    }
  }

  /************** ECC D1 **************/  
  // Moving into the D1 directory - etaM/phiM
  histoFile->cd(); dir_mod->cd(); dir_mod_ECC_D1->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    histoFile->cd(); dir_mod->cd(); dir_mod_ECC_D1->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECC_D1->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECC_D1_module[i][j]->Write(); 
    }
  }

  /************** ECC D2 **************/  
  // Moving into the D2 directory - etaM/phiM
  histoFile->cd(); dir_mod->cd(); dir_mod_ECC_D2->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    histoFile->cd(); dir_mod->cd(); dir_mod_ECC_D2->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECC_D2->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECC_D2_module[i][j]->Write(); 
    }
  }

  /************** ECC D3 **************/  
  // Moving into the D3 directory - etaM/phiM
  histoFile->cd(); dir_mod->cd(); dir_mod_ECC_D3->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    histoFile->cd(); dir_mod->cd(); dir_mod_ECC_D3->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECC_D3->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECC_D3_module[i][j]->Write(); 
    }
  }

  /************** ECA D1 **************/  
  // Moving into the D1 directory - etaM/phiM
  histoFile->cd(); dir_mod->cd(); dir_mod_ECA_D1->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    histoFile->cd(); dir_mod->cd(); dir_mod_ECA_D1->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECA_D1->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECA_D1_module[i][j]->Write(); 
    }
  }

  /************** ECA D2 **************/  
  // Moving into the D2 directory - etaM/phiM
  histoFile->cd(); dir_mod->cd(); dir_mod_ECA_D2->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    histoFile->cd(); dir_mod->cd(); dir_mod_ECA_D2->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECA_D2->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECA_D2_module[i][j]->Write(); 
    }
  }

  /************** ECA D3 **************/  
  // Moving into the D3 directory - etaM/phiM
  histoFile->cd(); dir_mod->cd(); dir_mod_ECA_D3->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    histoFile->cd(); dir_mod->cd(); dir_mod_ECA_D3->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECA_D3->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECA_D3_module[i][j]->Write(); 
    }
  }
  
  histoFile->cd();

  /*******************************************************************************/
  // 2) Fitting TH1D per each eta_module
  cout << "******************************************************************" << endl; 
  cout << "Preare to fit cluster dEdx histograms per each eta-phi module" << endl; 
  cout << "******************************************************************" << endl; 

  // Mapping etaM & phiM per layer in a map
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
  

  // Mapping etaM & phiM per layer in a map
  map<string, vector<int>*> m_phiM;
  m_phiM["IBL"]        = &detGeo::IBL_phiM;
  m_phiM["B_Layer"]    = &detGeo::Blayer_phiM;
  m_phiM["Layer_1"]    = &detGeo::Layer1_phiM;
  m_phiM["Layer_2"]    = &detGeo::Layer2_phiM;
  m_phiM["EndCapC_D1"] = &detGeo::EC_phiM;
  m_phiM["EndCapC_D2"] = &detGeo::EC_phiM;
  m_phiM["EndCapC_D3"] = &detGeo::EC_phiM;
  m_phiM["EndCapA_D1"] = &detGeo::EC_phiM;
  m_phiM["EndCapA_D2"] = &detGeo::EC_phiM;
  m_phiM["EndCapA_D3"] = &detGeo::EC_phiM;

  // Mapping bec  per layer in a map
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

  
  // List of detector layer to be read from the histo root file
  vector<string> v_layer = {"IBL", "B_Layer", "Layer_1", "Layer_2", "EndCapC_D1", "EndCapC_D2", "EndCapC_D3", "EndCapA_D1", "EndCapA_D2", "EndCapA_D3"};

  // Create TDirectory to store TH1D after fitting them 
  TDirectory *topDir = gDirectory;
  TDirectory *fitDir = nullptr; 
  if (topDir->GetDirectory("Fit_Eta_Phi_Modules")){
    fitDir = topDir->GetDirectory("Fit_Eta_Phi_Modules");
  } else {
    fitDir = topDir->mkdir("Fit_Eta_Phi_Modules");
  }

  
  // Directory to store the maps 2D of mpv, chi2R and Nentries
  // Name of the directory of the 2D maps
  string map2D_dirName = "Maps_2D_plot_etaModule";
  
  TDirectory *mapDir = nullptr;
  
  if (topDir->GetDirectory(map2D_dirName.c_str())){
    mapDir = topDir->GetDirectory(map2D_dirName.c_str());
  } else {
    mapDir = topDir->mkdir(map2D_dirName.c_str());
  } 

  
    
  // Reading the histograms in the file per each layer and eta/phi module
  // Loop over detector's layer
  for (const string& layer : v_layer) {

    // Moving to the top directory
    topDir->cd(); 
    
    // Declare TH2 for mpv, chi2, nentries maps
    string mpv_2D_name = "Modules_mpv_map_"+layer; 
    TH2D *mpv_2D = new TH2D(mpv_2D_name.c_str(),mpv_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, static_cast<int>(m_phiM[layer]->size()), (*m_phiM[layer])[0]-0.5, (*m_phiM[layer])[m_phiM[layer]->size()-1]+0.5);

    string rms_2D_name = "Modules_rms_map_"+layer; 
    TH2D *rms_2D = new TH2D(rms_2D_name.c_str(),rms_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, static_cast<int>(m_phiM[layer]->size()), (*m_phiM[layer])[0]-0.5, (*m_phiM[layer])[m_phiM[layer]->size()-1]+0.5);

    string chi2R_2D_name = "Modules_chi2R_map_"+layer; 
    TH2D *chi2R_2D = new TH2D(chi2R_2D_name.c_str(),chi2R_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, static_cast<int>(m_phiM[layer]->size()), (*m_phiM[layer])[0]-0.5, (*m_phiM[layer])[m_phiM[layer]->size()-1]+0.5);

    string Nentries_2D_name = "Modules_Nentries_map_"+layer; 
    TH2D *Nentries_2D = new TH2D(Nentries_2D_name.c_str(),Nentries_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, static_cast<int>(m_phiM[layer]->size()), (*m_phiM[layer])[0]-0.5, (*m_phiM[layer])[m_phiM[layer]->size()-1]+0.5);

    // Creating Directory to store the fit results
    fitDir->cd();
    TDirectory *layerDir;
    if (fitDir->GetDirectory(layer.c_str())){
      layerDir = fitDir->GetDirectory(layer.c_str());
    } else {
       layerDir = fitDir->mkdir(layer.c_str());
    }
  
    
    // Loop over eta modules
    for (const int& etaM : *m_etaM[layer]){
      // Creating Dir to store the fit results
      layerDir->cd();
      TDirectory *etaMDir;
      string etaMDir_name = "etaM_"+to_string(etaM);
      
      if (layerDir->GetDirectory(etaMDir_name.c_str())){
	etaMDir = layerDir->GetDirectory(etaMDir_name.c_str());
      } else {
	etaMDir = layerDir->mkdir(etaMDir_name.c_str());
      }
      
      // Going back to the top Dir to read the Histograms of the dEdx
      topDir->cd();
      
      // Name of the directory of the plot to be read
      string EtaMdirName = "Eta_Phi_Modules/"+layer+"/etaM_"+to_string(etaM)+"/";
      
      // Moving to the directory of the corresponding etaM in each layer 
      gDirectory->cd(EtaMdirName.c_str());
      
      // Get the current directory
      TDirectory *dir = gDirectory;
      // Get the list of all keys (objects) in the directory - aka the TH1D that I need to fit 
      TIter next(dir->GetListOfKeys());
      TKey *key;

      // Loop over phi modules
      for (const int& phiM : *m_phiM[layer]){
	// Histo name
       	string histoName = layer+"_dEdx_etaM_"+to_string(etaM)+"_phiM_"+to_string(phiM);

	key = (TKey*)next();
	
	// Get the class name of the object
	TClass *cl = gROOT->GetClass(key->GetClassName());

	
	// Check if the object is a histogram (TH1 derived class)
	if (cl->InheritsFrom("TH1")) {
	  // Cast the object to TH1F or TH1, etc.
	  TH1F *h_dEdx_beforeFit = (TH1F*)key->ReadObj();

	  // Clone the histogram
	  string h_dEdx_name = "Fit_"+layer+"_dEdx_etaM_"+to_string(etaM)+"_phiM_"+to_string(phiM);
	  TH1F* h_dEdx = (TH1F*)h_dEdx_beforeFit->Clone(h_dEdx_name.c_str());
	  h_dEdx->SetName(h_dEdx_name.c_str()); // Set a new title for the clone
	  h_dEdx->SetTitle(h_dEdx_name.c_str()); // Set a new title for the clone
	  
	
	  //Define the fit function name
	  string fitFunName = "fun_"+layer+"_dEdx_etaM_"+to_string(etaM)+"_phiM_"+to_string(phiM);
	  // Fitting the histogram
	  double mpv;
	  double chi2R;
	  double rms; 
	  int dEdx_N_entries = h_dEdx->GetEntries();

	  // Fitting function
	  TF1 *fitFun = new TF1(fitFunName.c_str(),fitPar::fitFunType.c_str());
	  
	  histoFit(h_dEdx, fitFun, fitPar::fitFunType, mpv, rms, fitPar::minN_entries, chi2R);
	
	  // print an error if ndf = 0
	  if(to_string(chi2R)=="inf") cout << "Error fit ndf=0 " << layer << " etaM " << etaM << " phiM " << phiM << endl;

	  // Moving in the right directory where I'll store the TH1D after the fit
	  etaMDir->cd();
	  h_dEdx->Write();
	  	  
	  // Filling 2D maps with mpv, chi2R and entries
	  int binX = mpv_2D->GetXaxis()->FindBin(etaM);
	  int binY = mpv_2D->GetYaxis()->FindBin(phiM);
	  int bin_n = mpv_2D->GetBin(binX, binY,0);
	  mpv_2D->SetBinContent(bin_n, mpv);
	  rms_2D->SetBinContent(bin_n, rms);
	  chi2R_2D->SetBinContent(bin_n, chi2R);
	  Nentries_2D->SetBinContent(bin_n, dEdx_N_entries); 
	  
	}
      }
    }
    
    // Saving 2D maps of mpv, chi2R, entries in the root file
    // Going back to the top Dir
    topDir->cd();
    mapDir->cd();
    
    // Setting proper axis label
    mpv_2D->GetXaxis()->SetTitle("#eta Module");
    mpv_2D->SetMinimum(0); 
    mpv_2D->GetYaxis()->SetTitle("#phi Module");

    rms_2D->GetXaxis()->SetTitle("#eta Module");
    rms_2D->SetMinimum(0); 
    rms_2D->GetYaxis()->SetTitle("#phi Module");

    chi2R_2D->GetXaxis()->SetTitle("#eta Module");
    chi2R_2D->SetMinimum(0); 
    chi2R_2D->GetYaxis()->SetTitle("#phi Module");

    Nentries_2D->GetXaxis()->SetTitle("#eta Module");
    Nentries_2D->GetYaxis()->SetTitle("#phi Module");
    
    // Saving maps 2D
    // mpv
    if(mapDir->Get(mpv_2D->GetName())){
      cout << "File " << mpv_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << mpv_2D->GetName() << " saved to " << file_name << endl;
      mpv_2D->Write();
    }
    // rms
    if(mapDir->Get(rms_2D->GetName())){
      cout << "File " << rms_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << rms_2D->GetName() << " saved to " << file_name << endl;
      rms_2D->Write();
    }
    // chi2R
    if(mapDir->Get(chi2R_2D->GetName())){
      cout << "File " << chi2R_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << chi2R_2D->GetName() << " saved to " << file_name << endl;
      chi2R_2D->Write();
    }
    // N_entries
    if(mapDir->Get(Nentries_2D->GetName())){
      cout << "File " << Nentries_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << Nentries_2D->GetName() << " saved to " << file_name << endl;
      Nentries_2D->Write();
    }
  }

  /*******************************************************************************/
  // 3) Finding outliers and making eta-module-slice TH1D of dEdx
  cout << "******************************************************************" << endl; 
  cout << "Looking for outliers" << endl; 
  cout << "Prepare to fill eta-module-slice dEdx histograms with not-outilier modules" << endl; 
  cout << "******************************************************************" << endl;

  // Create a Directory where I can store the EtaModule slice TH1F after the fit
  string etaM_slice_Fit_dir = "Fit_Eta_Modules_Slice";
  
  // Crete directories to store mpv and mpv error
  gDirectory->cd("/");
  gDirectory->mkdir(etaM_slice_Fit_dir.c_str()); 
  gDirectory->mkdir("Maps_2D_plot_etaModules_slice");

  // Create the directory where I can store the outliers modules
  gDirectory->cd("/");
  gDirectory->mkdir("Outliers");
    
  // Loop over detector's layer
  for (const string& layer : v_layer) {

    // Create a directory for the outliers per each layer
    gDirectory->cd("/");
    gDirectory->cd("Outliers");
    gDirectory->mkdir(layer.c_str());
    gDirectory->cd(layer.c_str()); 

    // Names for retrive the TH2D Maps and look for outliers
    string mpv_2D_name = "Modules_mpv_map_"+layer; 
    string rms_2D_name = "Modules_rms_map_"+layer; 
    
    // Going into the TDirectory where the mpv anfd rms maps are stored
    gDirectory->cd("/");
    gDirectory->cd("Maps_2D_plot_etaModule");
    TH2F* map_mpv = (TH2F*)gDirectory->Get(mpv_2D_name.c_str());
    TH2F* map_rms = (TH2F*)gDirectory->Get(rms_2D_name.c_str());

    // Create a 2D map to store the info: which module is an outlier or not
    // MPV outlier
    string outlier_mpv_2D_name = "Outlier_Modules_mpv_map_"+layer; 
    TH2D *outlier_mpv_2D = new TH2D(outlier_mpv_2D_name.c_str(),outlier_mpv_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, static_cast<int>(m_phiM[layer]->size()), (*m_phiM[layer])[0]-0.5, (*m_phiM[layer])[m_phiM[layer]->size()-1]+0.5);
    // RMS outlier
    string outlier_rms_2D_name = "Outlier_Modules_rms_map_"+layer; 
    TH2D *outlier_rms_2D = new TH2D(outlier_rms_2D_name.c_str(),outlier_rms_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, static_cast<int>(m_phiM[layer]->size()), (*m_phiM[layer])[0]-0.5, (*m_phiM[layer])[m_phiM[layer]->size()-1]+0.5);
    // Declare TH2 for etaModule slice MPV error, that is the spread of the MPV over all the not-outliers modules at the same etaM but different phiM 
    string mpv_error_2D_name = "Slice_mpv_spread_map_"+layer; 
    TH2D *mpv_error_2D = new TH2D(mpv_error_2D_name.c_str(),mpv_error_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, 1, -0.5, +0.5);

    // Loop over eta modules
    for (const int& etaM : *m_etaM[layer]){

      // Create a directory for the outliers per each layer
      string dirName = "Eta_modules_"+to_string(etaM);
      gDirectory->cd("/");
      gDirectory->cd("Outliers");
      gDirectory->cd(layer.c_str()); 
      gDirectory->mkdir(dirName.c_str());

      //Create a directory to store the dEdx TH1F of each etaModule slice
      string etaM_dir_name= "etaM_"+to_string(etaM);
      gDirectory->cd("/");
      gDirectory->cd("Eta_Modules_Slice");
      gDirectory->cd(layer.c_str()); 

      // Create a TH1F for the dEdx of each etaModule slice
      string h_dEdx_etaMslice_name = "IBL_dEdx_Slice_etaM_" + to_string(etaM); 
      TH1F *h_dEdx_etaM_slice = new TH1F(h_dEdx_etaMslice_name.c_str(),h_dEdx_etaMslice_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_dEdx_etaM_slice->SetName(h_dEdx_etaMslice_name.c_str());
      
      // Going into the TDirectory where the mpv anfd rms maps are stored
      gDirectory->cd("/");
      gDirectory->cd("Maps_2D_plot_etaModule");
   
      // TH1F to store the info of mpv and rms for all the etaModules at the same eta
      string tmp_name_h_mpv = "H_mpv_"+layer+"_same_eta_"+to_string(etaM);
      string tmp_name_h_rms = "H_rms_"+layer+"_same_eta_"+to_string(etaM);
      string tmp_name_h_mpv_noOutliers = "H_mpv_NoOutliers_"+layer+"_same_eta_"+to_string(etaM);
      
      TH1F *h_mpv_sameEta = new TH1F(tmp_name_h_mpv.c_str(),tmp_name_h_mpv.c_str(),500, 0.5, 2);
      TH1F *h_rms_sameEta = new TH1F(tmp_name_h_rms.c_str(),tmp_name_h_rms.c_str(),500, 0, 0.3);
      TH1F *h_mpv_sameEta_noOutliers = new TH1F(tmp_name_h_mpv_noOutliers.c_str(),tmp_name_h_mpv_noOutliers.c_str(),500, 0.5, 2);
      
      // Loop over phi modules
      for (const int& phiM : *m_phiM[layer]){

	// Getting the bin of each eta module
	int binX = map_mpv->GetXaxis()->FindBin(etaM);
	int binY = map_mpv->GetYaxis()->FindBin(phiM);
	int bin = map_mpv->GetBin(binX, binY,0);

	// Filling TH1D
	double mpv_val = map_mpv->GetBinContent(bin); 
	double rms_val = map_rms->GetBinContent(bin);

	// MPV and RMS are set to -1 if the dEdx TH1D has too less entries to be fitted
	// These values need  to be discarded
	if(mpv_val!=-1 && rms_val!=-1){
	  h_mpv_sameEta->Fill(mpv_val);
	  h_rms_sameEta->Fill(rms_val);
	}
      }

      // Set Axis Title to TH1F
      h_mpv_sameEta->GetXaxis()->SetTitle("MPV");
      h_mpv_sameEta->GetYaxis()->SetTitle("# of #eta-modules");

      h_rms_sameEta->GetXaxis()->SetTitle("RMS of MPV Distribution");
      h_rms_sameEta->GetYaxis()->SetTitle("# of #eta-modules");
      

      // Saving outliers plots
      gDirectory->cd("/Outliers");
      gDirectory->cd(layer.c_str()); 
      gDirectory->cd(dirName.c_str());

      // mpv
      if(gDirectory->Get(h_mpv_sameEta->GetName())){
	cout << "File " << h_mpv_sameEta->GetName() << " already exist, not saving it" << endl; 
      } else {
	cout << "File " << h_mpv_sameEta->GetName() << " saved to " << file_name << endl;
	h_mpv_sameEta->Write();
      }
      // rms
      if(gDirectory->Get(h_rms_sameEta->GetName())){
	cout << "File " << h_rms_sameEta->GetName() << " already exist, not saving it" << endl; 
      } else {
	cout << "File " << h_rms_sameEta->GetName() << " saved to " << file_name << endl;
	h_rms_sameEta->Write();
      }

      /*************************************************************************************************/
      // Looking for outliers
      // Loop again over phi modules to decide which are the outliers
      for (const int& phiM : *m_phiM[layer]){

	// Going into the TDirectory where the mpv anfd rms maps are stored
	gDirectory->cd("/");
	gDirectory->cd("Maps_2D_plot_etaModule");
	// Getting the value of mpv and rms for each etaModule
	int binX = map_mpv->GetXaxis()->FindBin(etaM);
	int binY = map_mpv->GetYaxis()->FindBin(phiM);
	int bin = map_mpv->GetBin(binX, binY,0);

	double mpv_val = map_mpv->GetBinContent(bin); 
	double rms_val = map_rms->GetBinContent(bin);

	// MPV and RMS are set to -1 if the dEdx TH1D has too less entries to be fitted
	// These values need  to be discarded
	if(mpv_val!=-1 && rms_val!=-1){

	  // Going into the TDirectory where the mpv anfd rms maps are stored
	  gDirectory->cd("/Outliers");
	  gDirectory->cd(layer.c_str()); 
	  gDirectory->cd(dirName.c_str());
	  // Getting the mean value of mpv/rms and sigma of the TH1D of all the etaModules at the same eta
	  double mpv_mean = h_mpv_sameEta->GetMean(); 
	  double mpv_sigma = h_mpv_sameEta->GetStdDev();
	  double rms_mean = h_rms_sameEta->GetMean(); 
	  double rms_sigma = h_rms_sameEta->GetStdDev();
	  
	  // Applying Chauvenet's criterion
	  // Evaluate the probability that a value is in the tails of the dataset distribution
	  double Z_mpv = TMath::Abs(mpv_val-mpv_mean)/mpv_sigma;
	  double Z_rms = TMath::Abs(rms_val-rms_mean)/rms_sigma;

	  double prob_mpv = 2.0*TMath::Prob(Z_mpv*Z_mpv,1)*h_mpv_sameEta->GetEntries();
	  double prob_rms = 2.0*TMath::Prob(Z_rms*Z_rms,1)*h_rms_sameEta->GetEntries();

	  // Put the module in the oultier map if it is an outlier
	  // If it is not an outlier it is used to make the EtaModule slice dEdx TH1F 
	  if(prob_mpv < 0.5){
	    outlier_mpv_2D->SetBinContent(bin,1);
	    cout << "MPV Outlier at " << layer << " etaM " << etaM << " phiM " << phiM << endl; 
	  } else if (prob_rms < 0.5){
	    outlier_rms_2D->SetBinContent(bin,1);
	    cout << "RMS Outlier at " << layer << " etaM " << etaM << " phiM " << phiM << endl;
	  } else {

	    // Name to retrive the TH1F of dEdx of this etaModule
	    string h_dEdx_etaM_name = layer+"_dEdx_etaM_"+to_string(etaM)+"_phiM_"+to_string(phiM);
	    
	    // Going into the TDirectory where it is saved
	    gDirectory->cd("/Eta_Phi_Modules");
	    gDirectory->cd(layer.c_str());
	    gDirectory->cd(etaM_dir_name.c_str());
	    
	    TH1F* h_dEdx_etaM = (TH1F*)gDirectory->Get(h_dEdx_etaM_name.c_str());

	    // Adding this etaModule to the etaSlice dEdx TH1F	    
	    h_dEdx_etaM_slice->Add(h_dEdx_etaM);

	    // Fill the TH1D with the mpv of the not-outlier modules
	    h_mpv_sameEta_noOutliers->Fill(mpv_val); 
	  } 

	}
	      
      }  // End of loop over phi modules

      // Saving outliers plots
      gDirectory->cd("/Outliers");
      gDirectory->cd(layer.c_str()); 
      gDirectory->cd(dirName.c_str());
      // mpv
      if(gDirectory->Get(h_mpv_sameEta_noOutliers->GetName())){
	cout << "File " << h_mpv_sameEta_noOutliers->GetName() << " already exist, not saving it" << endl; 
      } else {
	cout << "File " << h_mpv_sameEta_noOutliers->GetName() << " saved to " << file_name << endl;
	h_mpv_sameEta_noOutliers->Write();
      }

      
      // Saving the dEdx TH1F of the etaModule Slice
      gDirectory->cd("/");
      gDirectory->cd("Eta_Modules_Slice");
      gDirectory->cd(layer.c_str()); 
      // Saving TH1F to file
      h_dEdx_etaM_slice->Write();

      // Filling eta module slice mpv error in an 2D map
      int binX = mpv_error_2D->GetXaxis()->FindBin(etaM);
      int bin_n = mpv_error_2D->GetBin(binX, 1 ,0);      
      mpv_error_2D->SetBinContent(bin_n, h_mpv_sameEta_noOutliers->GetStdDev()); 
      
    } // End of loop over etaM

    // Saving MPV error per eta module slice
    gDirectory->cd("/");
    gDirectory->cd("Maps_2D_plot_etaModules_slice");
    if(gDirectory->Get(mpv_error_2D->GetName())){
      cout << "File " << mpv_error_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << mpv_error_2D->GetName() << " saved to " << file_name << endl;
      mpv_error_2D->Write();
    }


    // Saving the MPV and RMS outliers maps
    gDirectory->cd("/Outliers");
    gDirectory->cd(layer.c_str());

    // Set Axis Titles to TH2F
    outlier_mpv_2D->GetXaxis()->SetTitle("#eta module");
    outlier_mpv_2D->GetYaxis()->SetTitle("#phi module");

    outlier_rms_2D->GetXaxis()->SetTitle("#eta module");
    outlier_rms_2D->GetYaxis()->SetTitle("#phi module");

    if(gDirectory->Get(outlier_mpv_2D->GetName())){
      cout << "File " << outlier_mpv_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << outlier_mpv_2D->GetName() << " saved to " << file_name << endl;
      outlier_mpv_2D->Write();
    }
    // rms
    if(gDirectory->Get(outlier_rms_2D->GetName())){
      cout << "File " << outlier_rms_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << outlier_rms_2D->GetName() << " saved to " << file_name << endl;
      outlier_rms_2D->Write();
    }


  } // End of loop over detector layers

  
  /*******************************************************************************/
  // 3) Fitting TH1D per each eta_module
  cout << "******************************************************************" << endl; 
  cout << "Prepare to fit eta-module-slice dEdx histograms" << endl; 
  cout << "******************************************************************" << endl; 

  gDirectory->cd("/");
  
  // Loop over detector's layer
  for (const string& layer : v_layer) {

    // Declare TH2 for mpv, chi2, nentries maps
    string mpv_2D_name = "Slice_mpv_map_"+layer; 
    TH2D *mpv_2D = new TH2D(mpv_2D_name.c_str(),mpv_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, 1, -0.5, +0.5);

    string rms_2D_name = "Slice_rms_map_"+layer; 
    TH2D *rms_2D = new TH2D(rms_2D_name.c_str(),rms_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, 1, -0.5, +0.5);
    
    string chi2R_2D_name = "Slice_chi2R_map_"+layer; 
    TH2D *chi2R_2D = new TH2D(chi2R_2D_name.c_str(),chi2R_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, 1, -0.5, +0.5);

    string Nentries_2D_name = "Slice_Nentries_map_"+layer; 
    TH2D *Nentries_2D = new TH2D(Nentries_2D_name.c_str(),Nentries_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, 1, -0.5, +0.5); 
    
    // Create a directory to store the fit per each layer
    gDirectory->cd("/"); 
    gDirectory->cd(etaM_slice_Fit_dir.c_str());
    gDirectory->mkdir(layer.c_str()); 
     
    // Loop over eta modules
    for (const int& etaM : *m_etaM[layer]){
      
      // Going into the directory where the TH1F are stored
      gDirectory->cd("/");
      gDirectory->cd("Eta_Modules_Slice");
      gDirectory->cd(layer.c_str());

      // TH1F EtaModule Slice name
      string h_dEdx_etaMslice_name = "IBL_dEdx_Slice_etaM_" + to_string(etaM); 

      TH1F *h_dEdx_beforeFit = (TH1F*)gDirectory->Get(h_dEdx_etaMslice_name.c_str());

      	  
      // Clone the histogram
      string h_dEdx_name = "Fit_"+layer+"_dEdx_Slice_etaM_"+to_string(etaM);
      TH1F* h_dEdx = (TH1F*)h_dEdx_beforeFit->Clone(h_dEdx_name.c_str());
      h_dEdx->SetName(h_dEdx_name.c_str()); // Set a new title for the clone
      h_dEdx->SetTitle(h_dEdx_name.c_str()); // Set a new title for the clone
	  
      	
      //Define the fit function name
      string fitFunName = "fun_"+layer+"_dEdx_slice_etaM_"+to_string(etaM);
      // Fitting the histogram
      double mpv;
      double chi2R;
      double rms; 
      int dEdx_N_entries = h_dEdx->GetEntries();

      // Fitting function
      TF1 *fitFun = new TF1(fitFunName.c_str(),fitPar::fitFunType.c_str());
      
      histoFit(h_dEdx, fitFun, fitPar::fitFunType, mpv, rms, fitPar::minN_entries, chi2R);
      
      // print an error if ndf = 0
      if(to_string(chi2R)=="inf") cout << "Error fit ndf=0 " << layer << " etaM " << etaM << endl;

      // Filling 2D maps with mpv, chi2R and entries
      int binX = mpv_2D->GetXaxis()->FindBin(etaM);
      int bin_n = mpv_2D->GetBin(binX, 1 ,0);
      mpv_2D->SetBinContent(bin_n, mpv);
      rms_2D->SetBinContent(bin_n, rms);
      chi2R_2D->SetBinContent(bin_n, chi2R);
      Nentries_2D->SetBinContent(bin_n, dEdx_N_entries);
      
      // Moving in the right directory where I'll store the TH1D after the fit
      gDirectory->cd("/");
      gDirectory->cd(etaM_slice_Fit_dir.c_str());
      gDirectory->cd(layer.c_str());
      h_dEdx->Write();
      
    } // End of loop over Eta Module

    // Saving 2D maps of mpv, chi2R, entries in the root file
    // Going back to the top Dir
    gDirectory->cd("/Maps_2D_plot_etaModules_slice");

    // Setting proper axis label
    mpv_2D->GetXaxis()->SetTitle("#eta Module");
    mpv_2D->SetMinimum(0); 

    chi2R_2D->GetXaxis()->SetTitle("#eta Module");
    chi2R_2D->SetMinimum(0); 

    Nentries_2D->GetXaxis()->SetTitle("#eta Module");
    
    // Saving maps 2D
    // mpv
    mpv_2D->Write();
    // rms
    rms_2D->Write();
    // chi2R
    chi2R_2D->Write();
    // N_entries
    Nentries_2D->Write();    
    
  } // End of loop over detector layers

  cout << "******************************************************************" << endl; 
  cout << "All datasets processed!!!" << endl; 
  cout << "******************************************************************" << endl; 
    
  return 0; 
}
