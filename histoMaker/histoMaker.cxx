//Standard c++ libraries
#include <string>
#include <cmath>
#include <fstream>
#include <numeric> // for std::iota
#include <algorithm> // for std::find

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
#include "TCanvas.h"
#include "TApplication.h"
#include "TDirectory.h"

//Class of the TTree
#include "pixelClusterNtuple.h"

using namespace std;

namespace cuts{
  float pt_cut = 100; // Select only tracks with pt higher that pt_cut (Expressed in MeV)
  float d0_cut = 1.5;  // Select only tracks with |d0| < 1.5 mm  
  float SS_cut = 0;    // Select only tracks without share or split hits 
  float N_SiHits_cut = 6;  // Select only tracks that have at least 7 Si hits 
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
    std::cerr << "One argument is needed! Dataset name must be passed as an argument." << std::endl;
    return 1;
  } 

// Compute dEdx flag
bool computedEdx = true; 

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
  int binsdEdx = 240;

  // Limits for the dEdx Histogram
  float XmindEdx = 0;
  float XmaxdEdx = 9; 
   
  // Decleare the object of the pixelClusterNtuple class
  // vector<string> fileName = {"user.dario.41520702._000001.pixelClusterNtuple.root"};
  // vector<string> fileName = {"/eos/user/d/dario/dEdx2024_IDTIDE/user.dario/user.dario.41601489._000001.pixelClusterNtuple.root"};

  // vector<string> fileName = {"/eos/user/g/gemmec/Documents/dEdx_2023/DataFiles/user.dario.data15_13TeV.00279598*/*/*.root"};
  // vector<string> fileName = {"/eos/user/g/gemmec/Documents/dEdx_2023/DataFiles/user.dario.data15_13TeV.00280614*/*/*.root"};
  // vector<string> fileName = {"/eos/user/g/gemmec/Documents/dEdx_2023/DataFiles/user.dario.data15_13TeV.00284427*/*/*.root"};
  
  // vector<string> fileName = {"/eos/user/g/gemmec/Documents/dEdx_2023/DataFiles/user.dario.data23_13p6TeV.00451587*/*/*.root"};
  // vector<string> fileName = {"/eos/user/g/gemmec/Documents/dEdx_2023/DataFiles/user.dario.data23_13p6TeV.00452241*/*/*.root"};
  // vector<string> fileName = {"/eos/user/g/gemmec/Documents/dEdx_2023/DataFiles/user.dario.data23_13p6TeV.00455857*/*/*.root"};

  string fileName_input = argv[1];
  vector<string> fileName; 
  fileName.push_back(fileName_input); 
  //vector<string> fileName = {"/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data16/user.dario.data16_13TeV.00302393.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41620744._000001.pixelClusterNtuple.root"};
 
  TTree *PixelTree = nullptr;  
  pixelClusterNtuple t(PixelTree,fileName);
  
  //Getting the number of entries in the Tree
  Long64_t n_entries = t.fChain->GetEntriesFast();

  // Reading variables from the tree
  int                    run_number;
  vector<float>         *v_track_d0;
  vector<float>         *v_track_eta;
  vector<float>         *v_track_pt;  
  vector<float>         *v_track_p;  
  vector<float>         *v_track_isoPt30;
  vector<float>         *v_track_isoPt20;
  vector<unsigned char> *v_track_nPixelSharedHits;
  vector<unsigned char> *v_track_nPixelSplitHits;
  vector<float>  	*v_track_PixeldEdx;
  vector<unsigned char> *v_track_nOfContribPixelLayers;
  vector<unsigned char> *v_track_nUsedHitsdEdx;
  vector<unsigned char> *v_track_nOfIBLOverflowsdEdx;
  vector<unsigned char> *v_track_nPixelHits;
  vector<unsigned char> *v_track_nSCTHits;
  vector<unsigned char> *v_track_nTRTHits;
  vector<bool>          *v_track_muonMatched;
 
  vector<vector<int>>   *v_clu_on_trk_bec;
  vector<vector<int>>   *v_clu_on_trk_layer;
  vector<vector<int>>   *v_clu_on_trk_etaM;
  vector<vector<int>>   *v_clu_on_trk_phiM;
  vector<vector<float>> *v_clu_on_trk_dEdx;
  vector<vector<float>> *v_clu_on_trk_localPhi;
  vector<vector<float>> *v_clu_on_trk_localTheta;
  vector<vector<int>>   *v_clu_on_trk_Size;
  vector<vector<int>>   *v_clu_on_trk_SizePhi;
  vector<vector<int>>   *v_clu_on_trk_SizeZ;


  for (Long64_t jentry=0; jentry<2;jentry++) {  
//  for (Long64_t jentry=0; jentry<n_entries;jentry++) {
    t.fChain->GetEntry(jentry);
    Long64_t ientry = t.LoadTree(jentry);
    if (ientry < 0) break; 
    // Reading variables
    run_number         =  t.runNumber; 
  }
  std::cout << "File Opened " << run_number << std::endl;

  /************************************************************************************/
  // Collecting the SF
  cout << "|**************************************************************|" << endl;
  cout << " Collecting the SF from the cluster Tree" << endl;
  cout << "|**************************************************************|" << endl;

  string SF_file_name = "../TTree_SFs/data16_17.root";
  TFile *file = TFile::Open(SF_file_name.c_str(), "READ");
  if (!file || file->IsZombie()) {
    cerr << "Error: Could not open file " << SF_file_name << endl;
    return 1;
  }
  
  // Get the TTree from the file
  TTree *tree = dynamic_cast<TTree*>(file->Get("SFs_TTree"));
  if (!tree) {
    cerr << "Error: Could not find TTree 'SFs_TTree' in file " << SF_file_name << endl;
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

  // Setting vectors to store SFs and then plot in a TGraphErrors.
  vector<int> v_runNumber;
  vector<vector<double>> v_sf_IBL;
  vector<vector<double>> v_sf_BLayer;
  vector<vector<double>> v_sf_L1;
  vector<vector<double>> v_sf_ECA1;
  vector<vector<double>> v_sf_ECA2;
  vector<vector<double>> v_sf_ECA3; 
  vector<vector<double>> v_sf_ECC1;
  vector<vector<double>> v_sf_ECC2;
  vector<vector<double>> v_sf_ECC3; 

  // Loop over all entries in the TTree
  Long64_t nEntries = tree->GetEntries();
  cout << "Reading " << nEntries << " runs from the TTree:\n" << endl;

  for (int i = 0; i < tree->GetEntries(); ++i) {
    tree->GetEntry(i);
    // Filling run number vector
    v_runNumber.push_back(runNumber);

    // Temporary vector to store SF for this run
    vector<double> v_sf_IBL_thisRun;
    vector<double> v_sf_BLayer_thisRun;
    vector<double> v_sf_L1_thisRun;
    vector<double> v_sf_ECA1_thisRun;
    vector<double> v_sf_ECA2_thisRun;
    vector<double> v_sf_ECA3_thisRun;
    vector<double> v_sf_ECC1_thisRun; 
    vector<double> v_sf_ECC2_thisRun; 
    vector<double> v_sf_ECC3_thisRun; 

    // Loop over bec and layer ID to decide detector layer 
    for (size_t j = 0; j < layerID->size(); ++j) {

      //Selecting IBL
      if( bec->at(j)==detGeo::isBarrel && layerID->at(j)==detGeo::isIBL){
	for (float sf : SF->at(j)) {
	  v_sf_IBL_thisRun.push_back(sf);
	}
      }

      //Selecting B layer
      if( bec->at(j)==detGeo::isBarrel && layerID->at(j)==detGeo::isBlayer){
	for (float sf : SF->at(j)) {
	  v_sf_BLayer_thisRun.push_back(sf);
	}
      }

      //Selecting Layer 1
      if( bec->at(j)==detGeo::isBarrel && layerID->at(j)==detGeo::isLayer1){
	for (float sf : SF->at(j)) {
	  v_sf_L1_thisRun.push_back(sf);
	}
      }

      //Selecting ECA D1
      if( bec->at(j)==detGeo::isECA && layerID->at(j)==detGeo::isD1){
	for (float sf : SF->at(j)) {
	  v_sf_ECA1_thisRun.push_back(sf);
	}
      }

      //Selecting ECA D2
      if( bec->at(j)==detGeo::isECA && layerID->at(j)==detGeo::isD2){
	for (float sf : SF->at(j)) {
	  v_sf_ECA2_thisRun.push_back(sf);
	}
      }

      //Selecting ECA D3
      if( bec->at(j)==detGeo::isECA && layerID->at(j)==detGeo::isD3){
	for (float sf : SF->at(j)) {
	  v_sf_ECA3_thisRun.push_back(sf);
	}
      }

      //Selecting ECC D1
      if( bec->at(j)==detGeo::isECC && layerID->at(j)==detGeo::isD1){
	for (float sf : SF->at(j)) {
	  v_sf_ECC1_thisRun.push_back(sf);
	}
      }

      //Selecting ECC D2
      if( bec->at(j)==detGeo::isECC && layerID->at(j)==detGeo::isD2){
	for (float sf : SF->at(j)) {
	  v_sf_ECC2_thisRun.push_back(sf);
	}
      }

      //Selecting ECC D3
      if( bec->at(j)==detGeo::isECC && layerID->at(j)==detGeo::isD3){
	for (float sf : SF->at(j)) {
	  v_sf_ECC3_thisRun.push_back(sf);
	}
      }      
    } // End loop over detector layer

    // Filling the vectors with the sf per each run
    v_sf_IBL.push_back(v_sf_IBL_thisRun);
    v_sf_BLayer.push_back(v_sf_BLayer_thisRun);
    v_sf_L1.push_back(v_sf_L1_thisRun);
    v_sf_ECA1.push_back(v_sf_ECA1_thisRun);
    v_sf_ECA2.push_back(v_sf_ECA2_thisRun);
    v_sf_ECA3.push_back(v_sf_ECA3_thisRun);
    v_sf_ECC1.push_back(v_sf_ECC1_thisRun);
    v_sf_ECC2.push_back(v_sf_ECC2_thisRun);
    v_sf_ECC3.push_back(v_sf_ECC3_thisRun);
  }

  // Close the file
  file->Close();

  // Find the entry that match this Run number, to select the corrected SFs later
  int runID; 
  auto it = find(v_runNumber.begin(), v_runNumber.end(), run_number);

  if (it != v_runNumber.end()) {
    cout << "Found SFs for this ATLAS Run " << *it << endl;  
    runID = distance(v_runNumber.begin(), it);
  } else {
    cerr << "Can't find this ATLAS Run in the Cluster SFs Treee" << endl;
    return 1; 
  }

  cout << "|**************************************************************|" << endl;
  cout << " SFs collected and stored " << endl;
  cout << "|**************************************************************|" << endl;
  /************************************************************************************/
  
  //Create output file .root
  string file_name = "HistoFile_Run_" + to_string(run_number)+".root"; 
  TFile *ofile = new TFile(file_name.c_str(),"RECREATE");

  //Create directories for module level histograms
  TDirectory *dir_mod = ofile->mkdir("Eta_Phi_Modules");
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
  TDirectory *dir_etaMod = ofile->mkdir("Eta_Modules_Slice");
  TDirectory *dir_etaMod_IBL = dir_etaMod->mkdir("IBL");
  TDirectory *dir_etaMod_BLayer = dir_etaMod->mkdir("B_Layer");
  TDirectory *dir_etaMod_Layer1 = dir_etaMod->mkdir("Layer_1");
  TDirectory *dir_etaMod_Layer2 = dir_etaMod->mkdir("Layer_2");
  TDirectory *dir_etaMod_ECC_D1 = dir_etaMod->mkdir("EndCapC_D1");
  TDirectory *dir_etaMod_ECC_D2 = dir_etaMod->mkdir("EndCapC_D2");
  TDirectory *dir_etaMod_ECC_D3 = dir_etaMod->mkdir("EndCapC_D3");
  TDirectory *dir_etaMod_ECA_D1 = dir_etaMod->mkdir("EndCapA_D1");
  TDirectory *dir_etaMod_ECA_D2 = dir_etaMod->mkdir("EndCapA_D2");
  TDirectory *dir_etaMod_ECA_D3 = dir_etaMod->mkdir("EndCapA_D3");

  //Create directories for module level histograms
  TDirectory *dir_cluster = ofile->mkdir("ClusterPlots");
  //Create directories for dEdx
  TDirectory *dir_Track_dEdx = ofile->mkdir("Track_dEdx");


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
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::IBL_etaM.size()); i++){
    string h_name = "IBL_dEdx_etaM_" + to_string(detGeo::IBL_etaM[i]); 
    TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
    h_dEdx_IBL_etaM.push_back(h_tmp);
    h_tmp->SetName(h_name.c_str());
  }
  
  /************** B-layer **************/
  // Decleare histograms for B-layer
  vector<vector<TH1F*>> h_dEdx_Blayer_module(detGeo::Blayer_etaM.size(), vector<TH1F*>(detGeo::Blayer_phiM.size()));
  vector<TH1F*> h_dEdx_Blayer_etaM;

  // Modules 
  for(int i=0; i<static_cast<int>(detGeo::Blayer_etaM.size()); i++){
    for(int j=0; j<static_cast<int>(detGeo::Blayer_phiM.size()); j++){
      string h_name = "B_layer_dEdx_etaM_" + to_string(detGeo::Blayer_etaM[i]) + "_phiM_" + to_string(detGeo::Blayer_phiM[j]);
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_Blayer_module[i][j] = h_tmp; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::Blayer_etaM.size()); i++){
    string h_name = "B_layer_dEdx_etaM_" + to_string(detGeo::Blayer_etaM[i]); 
    TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
    h_dEdx_Blayer_etaM.push_back(h_tmp);
    h_tmp->SetName(h_name.c_str());
  }


  /************** Layer-1 **************/
  // Decleare histograms for Layer-1
  vector<vector<TH1F*>> h_dEdx_Layer1_module(detGeo::Layer1_etaM.size(), vector<TH1F*>(detGeo::Layer1_phiM.size()));
  vector<TH1F*> h_dEdx_Layer1_etaM;

  // Modules 
  for(int i=0; i<static_cast<int>(detGeo::Layer1_etaM.size()); i++){
    for(int j=0; j<static_cast<int>(detGeo::Layer1_phiM.size()); j++){
      string h_name = "Layer1_dEdx_etaM_" + to_string(detGeo::Layer1_etaM[i]) + "_phiM_" + to_string(detGeo::Layer1_phiM[j]);
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_Layer1_module[i][j] = h_tmp; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::Layer1_etaM.size()); i++){
    string h_name = "Layer1_dEdx_etaM_" + to_string(detGeo::Layer1_etaM[i]); 
    TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
    h_dEdx_Layer1_etaM.push_back(h_tmp);
    h_tmp->SetName(h_name.c_str());
  }

    /************** Layer-2 **************/
  // Decleare histograms for Layer-2
  vector<vector<TH1F*>> h_dEdx_Layer2_module(detGeo::Layer2_etaM.size(), vector<TH1F*>(detGeo::Layer2_phiM.size()));
  vector<TH1F*> h_dEdx_Layer2_etaM;

  // Modules 
  for(int i=0; i<static_cast<int>(detGeo::Layer2_etaM.size()); i++){
    for(int j=0; j<static_cast<int>(detGeo::Layer2_phiM.size()); j++){
      string h_name = "Layer2_dEdx_etaM_" + to_string(detGeo::Layer2_etaM[i]) + "_phiM_" + to_string(detGeo::Layer2_phiM[j]);
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_Layer2_module[i][j] = h_tmp; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::Layer2_etaM.size()); i++){
    string h_name = "Layer2_dEdx_etaM_" + to_string(detGeo::Layer2_etaM[i]); 
    TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
    h_dEdx_Layer2_etaM.push_back(h_tmp);
    h_tmp->SetName(h_name.c_str());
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
      string h_name_d1 = "ECC_D1_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d1 = new TH1F(h_name_d1.c_str(),h_name_d1.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d1->SetName(h_name_d1.c_str());
      h_dEdx_ECC_D1_module[i][j] = h_tmp_d1;
      // D2
      string h_name_d2 = "ECC_D2_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d2 = new TH1F(h_name_d2.c_str(),h_name_d2.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d2->SetName(h_name_d2.c_str());
      h_dEdx_ECC_D2_module[i][j] = h_tmp_d2;
      // D3
      string h_name_d3 = "ECC_D3_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d3 = new TH1F(h_name_d3.c_str(),h_name_d3.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d3->SetName(h_name_d3.c_str());
      h_dEdx_ECC_D3_module[i][j] = h_tmp_d3; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    //D1
    string h_name_d1 = "ECC_D1_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d1 = new TH1F(h_name_d1.c_str(),h_name_d1.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
    h_dEdx_ECC_D1_etaM.push_back(h_tmp_d1);
    h_tmp_d1->SetName(h_name_d1.c_str());
    //D2
    string h_name_d2 = "ECC_D2_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d2 = new TH1F(h_name_d2.c_str(),h_name_d2.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
    h_dEdx_ECC_D2_etaM.push_back(h_tmp_d2);
    h_tmp_d2->SetName(h_name_d2.c_str());
    //D3
    string h_name_d3 = "ECC_D3_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d3 = new TH1F(h_name_d3.c_str(),h_name_d3.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
    h_dEdx_ECC_D3_etaM.push_back(h_tmp_d3);
    h_tmp_d3->SetName(h_name_d3.c_str());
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
      string h_name_d1 = "ECA_D1_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d1 = new TH1F(h_name_d1.c_str(),h_name_d1.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d1->SetName(h_name_d1.c_str());
      h_dEdx_ECA_D1_module[i][j] = h_tmp_d1;
      // D2
      string h_name_d2 = "ECA_D2_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d2 = new TH1F(h_name_d2.c_str(),h_name_d2.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d2->SetName(h_name_d2.c_str());
      h_dEdx_ECA_D2_module[i][j] = h_tmp_d2;
      // D3
      string h_name_d3 = "ECA_D3_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d3 = new TH1F(h_name_d3.c_str(),h_name_d3.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
      h_tmp_d3->SetName(h_name_d3.c_str());
      h_dEdx_ECA_D3_module[i][j] = h_tmp_d3; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    //D1
    string h_name_d1 = "ECA_D1_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d1 = new TH1F(h_name_d1.c_str(),h_name_d1.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
    h_dEdx_ECA_D1_etaM.push_back(h_tmp_d1);
    h_tmp_d1->SetName(h_name_d1.c_str());
    //D2
    string h_name_d2 = "ECA_D2_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d2 = new TH1F(h_name_d2.c_str(),h_name_d2.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
    h_dEdx_ECA_D2_etaM.push_back(h_tmp_d2);
    h_tmp_d2->SetName(h_name_d2.c_str());
    //D3
    string h_name_d3 = "ECA_D3_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d3 = new TH1F(h_name_d3.c_str(),h_name_d3.c_str(),binsdEdx,XmindEdx,XmaxdEdx);
    h_dEdx_ECA_D3_etaM.push_back(h_tmp_d3);
    h_tmp_d3->SetName(h_name_d3.c_str());
  }

  /************** Cluster Size **************/
  
  // Declare histograms for Cluster  Charge 
  TH2F *h2_NPixY_Theta_IBL = new TH2F("h2_NPixY_Theta_IBL","h2_NPixY_Theta_IBL",60,-3,3,21,-0.5,20.5);
  TH2F *h2_NPixX_Phi_IBL  = new TH2F("h2_NPixX_Phi_IBL","h2_NPixX_Phi_IBL",60,-3,3,21,-0.5,20.5);
  TH2F *h2_NPixY_Theta_L0 = new TH2F("h2_NPixY_Theta_L0","h2_NPixY_Theta_L0",60,-3,3,21,-0.5,20.5);
  TH2F *h2_NPixX_Phi_L0   = new TH2F("h2_NPixX_Phi_L0","h2_NPixX_Phi_L0",60,-3,3,21,-0.5,20.5);
  TH2F *h2_NPixY_Theta_L1 = new TH2F("h2_NPixY_Theta_L1","h2_NPixY_Theta_L1",60,-3,3,21,-0.5,20.5);
  TH2F *h2_NPixX_Phi_L1   = new TH2F("h2_NPixX_Phi_L1","h2_NPixX_Phi_L1",60,-3,3,21,-0.5,20.5);
  TH2F *h2_NPixY_Theta_L2 = new TH2F("h2_NPixY_Theta_L2","h2_NPixY_Theta_L2",60,-3,3,21,-0.5,20.5);
  TH2F *h2_NPixX_Phi_L2   = new TH2F("h2_NPixX_Phi_L2","h2_NPixX_Phi_L2",60,-3,3,21,-0.5,20.5);


  /************** track dEdx  **************/

  // Declare histograms at tracklevel 
  TH2F *h2_dEdx_p = new TH2F("h2_dEdx_p","h2_dEdx_p",100,0,10,binsdEdx,XmindEdx,XmaxdEdx);
  TH1F *h1_dEdx = new TH1F("h1_dEdx","h1_dEdx",binsdEdx,XmindEdx,XmaxdEdx);
  // New Algorithm CG
  TH1F *h1_dEdx_new = new TH1F("h1_dEdx_new","h1_dEdx_new",binsdEdx,XmindEdx,XmaxdEdx);
  TH1F *h1_dEdxRMS_new = new TH1F("h1_dEdxRMS_new","h1_dEdxRMS_new",100, 0, 1);
  // Corrected with SF + new Algorithm CG
  TH1F *h1_dEdx_sf = new TH1F("h1_dEdx_withSF","h1_dEdx_withSF",binsdEdx,XmindEdx,XmaxdEdx);
  TH1F *h1_dEdxRMS_sf = new TH1F("h1_dEdxRMS_withSF","h1_dEdxRMS_withSF",100, 0, 1);

  
  // Decleare maps for track dEdx, RMS

  // dEdx before applying the SFs
  string trk_dEdx_2D_name = "trk_dEdx"; 
  TH2D *trk_dEdx_2D = new TH2D(trk_dEdx_2D_name.c_str(),trk_dEdx_2D_name.c_str(),100, -3.0, 3.0, 100, 0, 5);

  // NEw ALGO
  // dEdx with the new algorithm CG
  string trk_dEdx_2D_name_new = "trk_dEdx_new"; 
  TH2D *trk_dEdx_2D_new = new TH2D(trk_dEdx_2D_name_new.c_str(),trk_dEdx_2D_name_new.c_str(),100, -3.0, 3.0, 100, 0, 5);
  // dEdx RMS with the new algorithm CG
  string trk_dEdx_RMS_2D_name_new = "trk_dEdx_RMS_new"; 
  TH2D *trk_dEdx_RMS_2D_new = new TH2D(trk_dEdx_RMS_2D_name_new.c_str(),trk_dEdx_RMS_2D_name_new.c_str(),100, -3.0, 3.0, 100, 0, 5);

  // NEW ALGO + SF 
  // dEdx after applying the SFs
  string trk_dEdx_2D_name_withSF = "trk_dEdx_withSF"; 
  TH2D *trk_dEdx_2D_withSF = new TH2D(trk_dEdx_2D_name_withSF.c_str(),trk_dEdx_2D_name_withSF.c_str(),100, -3.0, 3.0, 100, 0, 5);
  // dEdx RMS after applying the SFs
  string trk_dEdx_RMS_2D_name_withSF = "trk_dEdx_RMS_withSF"; 
  TH2D *trk_dEdx_RMS_2D_withSF = new TH2D(trk_dEdx_RMS_2D_name_withSF.c_str(),trk_dEdx_RMS_2D_name_withSF.c_str(),100, -3.0, 3.0, 100, 0, 5);


  // Declare other useful variables
  float trackdEdx, trackdEdx_weighted, RMStrackdEdx, RMStrackdEdx_weighted;
  float temp_Sum1;	
  std::vector<float> clusterdEdx, clusterdEdx_weighted;
  std::vector<float> clusterdEdx_new;
  int nUSEDpixelhits;
 
 
  
  // Reading data and filling the Histograms
  //  for (Long64_t jentry=0; jentry<n_entries;jentry++) {
  for (Long64_t jentry=0; jentry<1000;jentry++) {
    t.fChain->GetEntry(jentry);
    Long64_t ientry = t.LoadTree(jentry);
    if (ientry < 0) break;

    if((jentry%1000)== 0)std::cout << "Processing TTree" << std::endl;
         
    // Reading variables
    v_track_d0              = t.track_d0;
    v_track_pt              = t.track_pt;
    v_track_eta              = t.track_eta;
    v_track_p               = t.track_p;
    v_track_isoPt30   	    = t.track_isoPt30;
    v_track_isoPt20         = t.track_isoPt20;
    v_track_nPixelSharedHits    = t.track_nPixelSharedHits;
    v_track_nPixelSplitHits     = t.track_nPixelSplitHits;
    v_track_PixeldEdx           = t.track_nPixeldEdx;
    v_track_nOfContribPixelLayers = t.track_nOfContribPixelLayers;
    v_track_nUsedHitsdEdx         = t.track_nUsedHitsdEdx;
    v_track_nOfIBLOverflowsdEdx   = t.track_nOfIBLOverflowsdEdx;
    v_track_nPixelHits       = t.track_nPixelHits;
    v_track_nSCTHits         = t.track_nSCTHits;
    v_track_nTRTHits         = t.track_nTRTHits;
    v_track_muonMatched      = t.track_muonMatched;   
    v_clu_on_trk_layer      = t.clus_on_trk_layer;
    v_clu_on_trk_dEdx       = t.clus_on_trk_dEdx;
    v_clu_on_trk_bec        = t.clus_on_trk_bec; 
    v_clu_on_trk_etaM       = t.clus_on_trk_eta_module;
    v_clu_on_trk_phiM       = t.clus_on_trk_phi_module;
    v_clu_on_trk_localPhi   = t.clus_on_trk_localPhi;
    v_clu_on_trk_localTheta = t.clus_on_trk_localTheta;
    v_clu_on_trk_Size       = t.clus_on_trk_size;
    v_clu_on_trk_SizePhi    = t.clus_on_trk_sizePhi;
    v_clu_on_trk_SizeZ      = t.clus_on_trk_sizeZ;

    // Loop over the tracks 
    for(int t=0; t< static_cast<int>((*v_clu_on_trk_dEdx).size());t++){

      // Selecting good tracks base on pt and d0, Shared/Split cluster and min number of Si hits cuts as defined in namespace cuts
      float track_d0_val = (*v_track_d0)[t];
      float track_pt_val = (*v_track_pt)[t]; 
      float track_SS_val = (*v_track_nPixelSharedHits)[t] + (*v_track_nPixelSplitHits)[t];
      float track_SiHits_val = (*v_track_nPixelHits)[t] + (*v_track_nSCTHits)[t];
      float track_muonMatched_val = (*v_track_muonMatched)[t];
      float track_isoPt30_val     = (*v_track_isoPt30)[t];

      //      if(abs(track_d0_val) < cuts::d0_cut && track_pt_val > cuts::pt_cut) {
      //       if(abs(track_d0_val) < cuts::d0_cut && track_pt_val > cuts::pt_cut && track_SS_val == cuts::SS_cut && track_SiHits_val > cuts::N_SiHits_cut && track_isoPt30_val < 300 && track_muonMatched_val==0) {
      if(abs(track_d0_val) < cuts::d0_cut && (*v_track_p)[t] > 0 && track_SS_val == cuts::SS_cut && track_SiHits_val > cuts::N_SiHits_cut && track_isoPt30_val < 300 && (*v_track_PixeldEdx)[t]>0) {
      
      
	// Initialize useful variables for the dEdx computation     
  	nUSEDpixelhits = 0;
 	trackdEdx = 0;
 	trackdEdx_weighted = 0;
	RMStrackdEdx = 0;
	RMStrackdEdx_weighted = 0;
	temp_Sum1 = 0;
	clusterdEdx.clear();
	clusterdEdx_new.clear();
	clusterdEdx_weighted.clear();

	// Filling map pt vs track dEdx, Claudia's plot for low beta-gamma particles.  
	h2_dEdx_p->Fill((*v_track_p)[t]/1000, (*v_track_PixeldEdx)[t]);
	// Filling histogram and map of trk dEdx before applying the SFs
	h1_dEdx->Fill((*v_track_PixeldEdx)[t]);
	trk_dEdx_2D->Fill((*v_track_eta)[t],(*v_track_PixeldEdx)[t]);

	  
	  // Loop over the clusters
	  for(int c=0; c< static_cast<int>((*v_clu_on_trk_dEdx)[t].size());c++){

	    // Controll that dEdx is positive
	    if(static_cast<int>((*v_clu_on_trk_dEdx)[t][c]>=0)){

	      // Filling cluster dEdx vectors for calculate the dEdx with the new algorithm
	      clusterdEdx_new.push_back((*v_clu_on_trk_dEdx)[t][c]);

	  
	      // Define etaM and phiM index to map etaM/phiM into the correct position in the TH1F array 
	      int etaM_index_pix = (*v_clu_on_trk_etaM)[t][c] + 6;
	      int etaM_index_IBL = (*v_clu_on_trk_etaM)[t][c] + 10;
	      int phiM_index = (*v_clu_on_trk_phiM)[t][c];
	      int etaM_index_ec = (*v_clu_on_trk_etaM)[t][c]; 
	    
	      //Selecting IBL clusters
	      if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isIBL){
		// Filling histograms for the etaM slices
		h_dEdx_IBL_etaM[etaM_index_IBL]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		h_dEdx_IBL_module[etaM_index_IBL][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
		// fill the cluster size information
		h2_NPixY_Theta_IBL->Fill((*v_clu_on_trk_localTheta)[t][c], (*v_clu_on_trk_SizeZ)[t][c]);
		h2_NPixX_Phi_IBL->Fill((*v_clu_on_trk_localPhi)[t][c], (*v_clu_on_trk_SizePhi)[t][c]);
		// Fill the cluster dEdx vectors
		double corrected_dEdx = (*v_clu_on_trk_dEdx)[t][c] * v_sf_IBL[runID][etaM_index_IBL];  
		clusterdEdx.push_back(corrected_dEdx);
	      }
	
	      //Selecting B-layer clusters
	      else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isBlayer){
		// Filling histograms for the etaM slices
		h_dEdx_Blayer_etaM[etaM_index_pix]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		h_dEdx_Blayer_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
		// fill the cluster size information
		h2_NPixY_Theta_L0->Fill((*v_clu_on_trk_localTheta)[t][c], (*v_clu_on_trk_SizeZ)[t][c]);
		h2_NPixX_Phi_L0->Fill((*v_clu_on_trk_localPhi)[t][c], (*v_clu_on_trk_SizePhi)[t][c]);
		// Fill the cluster dEdx vectors
		double corrected_dEdx = (*v_clu_on_trk_dEdx)[t][c] * v_sf_BLayer[runID][etaM_index_pix];  
		clusterdEdx.push_back(corrected_dEdx);	      
	      }

	      //Selecting Layer1 clusters
	      else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isLayer1){
		// Filling histograms for the etaM slices
		h_dEdx_Layer1_etaM[etaM_index_pix]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		h_dEdx_Layer1_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
		// fill the cluster size information
		h2_NPixY_Theta_L1->Fill((*v_clu_on_trk_localTheta)[t][c], (*v_clu_on_trk_SizeZ)[t][c]);
		h2_NPixX_Phi_L1->Fill((*v_clu_on_trk_localPhi)[t][c], (*v_clu_on_trk_SizePhi)[t][c]);
		// Fill the cluster dEdx vectors
		double corrected_dEdx = (*v_clu_on_trk_dEdx)[t][c] * v_sf_L1[runID][etaM_index_pix];  
		clusterdEdx.push_back(corrected_dEdx);	      	      
	      }

	      //Selecting Layer2 clusters
	      else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isLayer2){
		// Filling histograms for the etaM slices
		h_dEdx_Layer2_etaM[etaM_index_pix]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		h_dEdx_Layer2_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
		// fill the cluster size information
		h2_NPixY_Theta_L2->Fill((*v_clu_on_trk_localTheta)[t][c], (*v_clu_on_trk_SizeZ)[t][c]);
		h2_NPixX_Phi_L2->Fill((*v_clu_on_trk_localPhi)[t][c], (*v_clu_on_trk_SizePhi)[t][c]);
		// Fill the cluster dEdx vectors
		double corrected_dEdx = (*v_clu_on_trk_dEdx)[t][c] * 1 ; // Layer 2 is not corrected, it is the reference   
		clusterdEdx.push_back(corrected_dEdx);	      	      
	      }

	      //Selecting ECC D1 clusters
	      else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD1){
		// Filling histograms for the etaM slices
		h_dEdx_ECC_D1_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		h_dEdx_ECC_D1_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		// Fill the cluster dEdx vectors
		double corrected_dEdx = (*v_clu_on_trk_dEdx)[t][c] * v_sf_ECC1[runID][etaM_index_ec];  
		clusterdEdx.push_back(corrected_dEdx);	      
	      }

	      //Selecting ECC D2 clusters
	      else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD2){
		// Filling histograms for the etaM slices
		h_dEdx_ECC_D2_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		h_dEdx_ECC_D2_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		// Fill the cluster dEdx vectors
		double corrected_dEdx = (*v_clu_on_trk_dEdx)[t][c] * v_sf_ECC2[runID][etaM_index_ec];  
		clusterdEdx.push_back(corrected_dEdx);	      
	      }

	      //Selecting ECC D3 clusters
	      else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD3){
		// Filling histograms for the etaM slices
		h_dEdx_ECC_D3_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		h_dEdx_ECC_D3_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		// Fill the cluster dEdx vectors
		double corrected_dEdx = (*v_clu_on_trk_dEdx)[t][c] * v_sf_ECC3[runID][etaM_index_ec];  
		clusterdEdx.push_back(corrected_dEdx);	      
	      }

	      //Selecting ECA D1 clusters
	      if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD1){
		// Filling histograms for the etaM slices
		h_dEdx_ECA_D1_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		h_dEdx_ECA_D1_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		// Fill the cluster dEdx vectors
		double corrected_dEdx = (*v_clu_on_trk_dEdx)[t][c] * v_sf_ECA1[runID][etaM_index_ec];  
		clusterdEdx.push_back(corrected_dEdx);	      
	      }

	      //Selecting ECA D2 clusters
	      else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD2){
		// Filling histograms for the etaM slices
		h_dEdx_ECA_D2_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		h_dEdx_ECA_D2_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		// Fill the cluster dEdx vectors
		double corrected_dEdx = (*v_clu_on_trk_dEdx)[t][c] * v_sf_ECA2[runID][etaM_index_ec];  
		clusterdEdx.push_back(corrected_dEdx);	      
	      }

	      //Selecting ECA D3 clusters
	      else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD3){
		// Filling histograms for the etaM slices
		h_dEdx_ECA_D3_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		h_dEdx_ECA_D3_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]);
		// Fill the cluster dEdx vectors
		double corrected_dEdx = (*v_clu_on_trk_dEdx)[t][c] * v_sf_ECA3[runID][etaM_index_ec];  
		clusterdEdx.push_back(corrected_dEdx);	      
	      }	     
	    }
	  } // End of loop over the clusters

	  // +++++++ new dEdx +++++ 
	  // Compute the number of used hits for each track
	  if (clusterdEdx_new.size()>1 && clusterdEdx_new.size()<5) {
	    nUSEDpixelhits = clusterdEdx_new.size() - 1;
	  } else if (clusterdEdx_new.size()>4) {nUSEDpixelhits = clusterdEdx_new.size() - 2;
	  } else {nUSEDpixelhits=clusterdEdx_new.size();}
	
	  // Sort the cluster charge vectors
	  std::sort(clusterdEdx_new.begin(),clusterdEdx_new.end());		
	  for(Int_t il = 0; il < nUSEDpixelhits; il++)trackdEdx += clusterdEdx_new[il];
	  trackdEdx= trackdEdx/nUSEDpixelhits;	
	
	  // Compute RMS of Track dEdx standard and with weights	
	  temp_Sum1=0;
	  for(Int_t il = 0; il < nUSEDpixelhits; il++) temp_Sum1 += (clusterdEdx_new[il]-trackdEdx)*(clusterdEdx_new[il]-trackdEdx);
	  RMStrackdEdx= sqrt(temp_Sum1/nUSEDpixelhits)/trackdEdx;	

	  // Selecting just track with more than one hit
	  // In order to avoid RMS=0, that happens when cluster_dEdx == track_dEdx because you have just one point in the track
	  if(nUSEDpixelhits>1){
	    // Filling the histograms and maps with the dEdx corrected 
	    h1_dEdx_new   ->Fill(trackdEdx);
	    h1_dEdxRMS_new->Fill(RMStrackdEdx);
	    trk_dEdx_2D_new->Fill((*v_track_eta)[t],trackdEdx); 
	    trk_dEdx_RMS_2D_new->Fill((*v_track_eta)[t],RMStrackdEdx); 	  
	  }

	  // Initialize useful variables for the dEdx computation     
	  nUSEDpixelhits = 0;
	  trackdEdx = 0;
	  trackdEdx_weighted = 0;
	  RMStrackdEdx = 0;
	  RMStrackdEdx_weighted = 0;
	  temp_Sum1 = 0;
	
	  // +++++++ new dEdx + SF +++++ 
	  // Compute the number of used hits for each track
	  if (clusterdEdx.size()>1 && clusterdEdx.size()<5) {nUSEDpixelhits = clusterdEdx.size() - 1;
	  } else if (clusterdEdx.size()>4) {nUSEDpixelhits = clusterdEdx.size() - 2;
	  } else {nUSEDpixelhits=clusterdEdx.size();}
	
	  // Sort the cluster charge vectors
	  std::sort(clusterdEdx.begin(),clusterdEdx.end());		
	  for(Int_t il = 0; il < nUSEDpixelhits; il++)trackdEdx += clusterdEdx[il];
	  trackdEdx= trackdEdx/nUSEDpixelhits;	
	
	  // Compute RMS of Track dEdx standard and with weights	
	  temp_Sum1=0;
	  for(Int_t il = 0; il < nUSEDpixelhits; il++) temp_Sum1 += (clusterdEdx[il]-trackdEdx)*(clusterdEdx[il]-trackdEdx);
	  RMStrackdEdx= sqrt(temp_Sum1/nUSEDpixelhits)/trackdEdx;	

	  // Selecting just track with more than one hit
	  // In order to avoid RMS=0, that happens when cluster_dEdx == track_dEdx because you have just one point in the track
	  if(nUSEDpixelhits>1){
	    // Filling the histograms and maps with the dEdx corrected 
	    h1_dEdx_sf   ->Fill(trackdEdx);
	    h1_dEdxRMS_sf->Fill(RMStrackdEdx);
	    trk_dEdx_2D_withSF->Fill((*v_track_eta)[t],trackdEdx); 
	    trk_dEdx_RMS_2D_withSF->Fill((*v_track_eta)[t],RMStrackdEdx); 	  
	  }
	
		
      } // End of if for track selection

    } // End of foor loop over the tracks
    
  } // End of loop over Tree entries
  
  
  
  
  // Saving dE/dx histograms 

  /***************** IBL ****************/
  // Moving into the IBL directory - etaSlices
  dir_etaMod->cd(); dir_etaMod_IBL->cd(); 
  // Saving TH1F for etaM slices
  for(int i=0; i<static_cast<int>(detGeo::IBL_etaM.size()); i++){
    h_dEdx_IBL_etaM[i]->Write(); 
  }
  
  // Moving into the IBL directory - etaM/phiM
  ofile->cd(); dir_mod->cd(); dir_mod_IBL->cd();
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
  // Moving into the B-Layer directory - etaSlices
  ofile->cd(); dir_etaMod->cd(); dir_etaMod_BLayer->cd(); 
  // Saving TH1F for etaM slices
  for(int i=0; i<static_cast<int>(detGeo::Blayer_etaM.size()); i++){
    h_dEdx_Blayer_etaM[i]->Write(); 
  }
  
  // Moving into the B-Layer directory - etaM/phiM
  ofile->cd(); dir_mod->cd(); dir_mod_BLayer->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::Blayer_etaM.size()); i++){
    ofile->cd(); dir_mod->cd(); dir_mod_BLayer->cd();
    string dir_name = "etaM_" + to_string(detGeo::Blayer_etaM[i]);
    TDirectory *dir_etaM = dir_mod_BLayer->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::Blayer_phiM.size()); j++){
      h_dEdx_Blayer_module[i][j]->Write(); 
    }
  }

  /************** Layer-1 **************/
  // Moving into the Layer-1 directory - etaSlices
  ofile->cd(); dir_etaMod->cd(); dir_etaMod_Layer1->cd(); 
  // Saving TH1F for etaM slices
  for(int i=0; i<static_cast<int>(detGeo::Layer1_etaM.size()); i++){
    h_dEdx_Layer1_etaM[i]->Write(); 
  }
  
  // Moving into the Layer-1 directory - etaM/phiM
  ofile->cd(); dir_mod->cd(); dir_mod_Layer1->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::Layer1_etaM.size()); i++){
    ofile->cd(); dir_mod->cd(); dir_mod_Layer1->cd();
    string dir_name = "etaM_" + to_string(detGeo::Layer1_etaM[i]);
    TDirectory *dir_etaM = dir_mod_Layer1->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::Layer1_phiM.size()); j++){
      h_dEdx_Layer1_module[i][j]->Write(); 
    }
  }

  /************** Layer-2 **************/
  // Moving into the Layer-2 directory - etaSlices
  ofile->cd(); dir_etaMod->cd(); dir_etaMod_Layer2->cd(); 
  // Saving TH1F for etaM slices
  for(int i=0; i<static_cast<int>(detGeo::Layer2_etaM.size()); i++){
    h_dEdx_Layer2_etaM[i]->Write(); 
  }
  
  // Moving into the Layer-2 directory - etaM/phiM
  ofile->cd(); dir_mod->cd(); dir_mod_Layer2->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::Layer2_etaM.size()); i++){
    ofile->cd(); dir_mod->cd(); dir_mod_Layer2->cd();
    string dir_name = "etaM_" + to_string(detGeo::Layer2_etaM[i]);
    TDirectory *dir_etaM = dir_mod_Layer2->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::Layer2_phiM.size()); j++){
      h_dEdx_Layer2_module[i][j]->Write(); 
    }
  }

  /************** ECC D1 **************/
  // Moving into the ECC D1 directory - etaSlices
  ofile->cd(); dir_etaMod->cd(); dir_etaMod_ECC_D1->cd(); 
  // Saving TH1F for etaM slices
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    h_dEdx_ECC_D1_etaM[i]->Write(); 
  }
  
  // Moving into the D1 directory - etaM/phiM
  ofile->cd(); dir_mod->cd(); dir_mod_ECC_D1->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    ofile->cd(); dir_mod->cd(); dir_mod_ECC_D1->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECC_D1->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECC_D1_module[i][j]->Write(); 
    }
  }

  /************** ECC D2 **************/
  // Moving into the ECC D2 directory - etaSlices
  ofile->cd(); dir_etaMod->cd(); dir_etaMod_ECC_D2->cd(); 
  // Saving TH1F for etaM slices
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    h_dEdx_ECC_D2_etaM[i]->Write(); 
  }
  
  // Moving into the D2 directory - etaM/phiM
  ofile->cd(); dir_mod->cd(); dir_mod_ECC_D2->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    ofile->cd(); dir_mod->cd(); dir_mod_ECC_D2->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECC_D2->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECC_D2_module[i][j]->Write(); 
    }
  }

  /************** ECC D3 **************/
  // Moving into the ECC D3 directory - etaSlices
  ofile->cd(); dir_etaMod->cd(); dir_etaMod_ECC_D3->cd(); 
  // Saving TH1F for etaM slices
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    h_dEdx_ECC_D3_etaM[i]->Write(); 
  }
  
  // Moving into the D3 directory - etaM/phiM
  ofile->cd(); dir_mod->cd(); dir_mod_ECC_D3->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    ofile->cd(); dir_mod->cd(); dir_mod_ECC_D3->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECC_D3->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECC_D3_module[i][j]->Write(); 
    }
  }

  /************** ECA D1 **************/
  // Moving into the ECA D1 directory - etaSlices
  ofile->cd(); dir_etaMod->cd(); dir_etaMod_ECA_D1->cd(); 
  // Saving TH1F for etaM slices
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    h_dEdx_ECA_D1_etaM[i]->Write(); 
  }
  
  // Moving into the D1 directory - etaM/phiM
  ofile->cd(); dir_mod->cd(); dir_mod_ECA_D1->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    ofile->cd(); dir_mod->cd(); dir_mod_ECA_D1->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECA_D1->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECA_D1_module[i][j]->Write(); 
    }
  }

  /************** ECA D2 **************/
  // Moving into the ECA D2 directory - etaSlices
  ofile->cd(); dir_etaMod->cd(); dir_etaMod_ECA_D2->cd(); 
  // Saving TH1F for etaM slices
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    h_dEdx_ECA_D2_etaM[i]->Write(); 
  }
  
  // Moving into the D2 directory - etaM/phiM
  ofile->cd(); dir_mod->cd(); dir_mod_ECA_D2->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    ofile->cd(); dir_mod->cd(); dir_mod_ECA_D2->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECA_D2->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECA_D2_module[i][j]->Write(); 
    }
  }

  /************** ECA D3 **************/
  // Moving into the ECA D3 directory - etaSlices
  ofile->cd(); dir_etaMod->cd(); dir_etaMod_ECA_D3->cd(); 
  // Saving TH1F for etaM slices
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    h_dEdx_ECA_D3_etaM[i]->Write(); 
  }
  
  // Moving into the D3 directory - etaM/phiM
  ofile->cd(); dir_mod->cd(); dir_mod_ECA_D3->cd();
  // Saving TH1F for etaM/phiM
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    ofile->cd(); dir_mod->cd(); dir_mod_ECA_D3->cd();
    string dir_name = "etaM_" + to_string(detGeo::EC_etaM[i]);
    TDirectory *dir_etaM = dir_mod_ECA_D3->mkdir(dir_name.c_str());
    dir_etaM->cd();
    for(int j=0; j<static_cast<int>(detGeo::EC_phiM.size()); j++){
      h_dEdx_ECA_D3_module[i][j]->Write(); 
    }
  }


  /************** Cluster Plots  **************/
  // Moving into the Cluster plots  directory 
  ofile->cd(); dir_cluster->cd();
  // Saving TH2F
    h2_NPixY_Theta_IBL ->Write();
    h2_NPixX_Phi_IBL  ->Write();
    h2_NPixY_Theta_L0 ->Write();
    h2_NPixX_Phi_L0   ->Write();
    h2_NPixY_Theta_L1 ->Write();
    h2_NPixX_Phi_L1   ->Write();
    h2_NPixY_Theta_L2 ->Write();
    h2_NPixX_Phi_L2   ->Write();

  /************** Track dEdx Plots  **************/
  // Moving into the dEdx plots  directory 
  ofile->cd(); dir_Track_dEdx->cd();
  h2_dEdx_p ->Write();
  // dEdx
  h1_dEdx->GetXaxis()->SetTitle("track dEdx [a.u.]");
  h1_dEdx_new->GetXaxis()->SetTitle("track dEdx [a.u.]");
  h1_dEdx_sf->GetXaxis()->SetTitle("track dEdx [a.u.]");
  // RMS
  h1_dEdxRMS_new->GetXaxis()->SetTitle("track dEdx RMS [a.u]");
  h1_dEdxRMS_sf->GetXaxis()->SetTitle("track dEdx RMS [a.u.]"); 
  
  h1_dEdx  ->Write();
  h1_dEdx_new->Write();
  h1_dEdxRMS_new->Write();
  h1_dEdx_sf->Write();
  h1_dEdxRMS_sf->Write();
  
  trk_dEdx_2D_withSF->GetXaxis()->SetTitle("track #eta");
  trk_dEdx_2D->GetXaxis()->SetTitle("track #eta");
  trk_dEdx_2D_withSF->GetXaxis()->SetTitle("track dEdx [a.u]");
  trk_dEdx_2D->GetYaxis()->SetTitle("track dEdx [a.u]");
  trk_dEdx_RMS_2D_withSF->GetXaxis()->SetTitle("track #eta");
  trk_dEdx_RMS_2D_withSF->GetXaxis()->SetTitle("track dEdx-RMS");
  trk_dEdx_2D_withSF->SetDrawOption("colz");
  trk_dEdx_RMS_2D_withSF->SetDrawOption("colz");
  trk_dEdx_2D->Write(); 
  trk_dEdx_2D_withSF->Write(); 
  trk_dEdx_RMS_2D_withSF->Write(); 

  trk_dEdx_2D_new->GetXaxis()->SetTitle("track dEdx [a.u]");
  trk_dEdx_2D->GetYaxis()->SetTitle("track dEdx [a.u]");
  trk_dEdx_RMS_2D_new->GetXaxis()->SetTitle("track #eta");
  trk_dEdx_RMS_2D_new->GetXaxis()->SetTitle("track dEdx-RMS");
  trk_dEdx_2D_new->SetDrawOption("colz");
  trk_dEdx_RMS_2D_new->SetDrawOption("colz");
  trk_dEdx_2D_new->Write(); 
  trk_dEdx_RMS_2D_new->Write(); 

  ofile->cd(); 
  //app.Run(true); 
  
  return 0; 
}
