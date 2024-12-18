//Standard c++ libraries
#include <string>
#include <cmath>
#include <fstream>
#include <numeric> // for std::iota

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

namespace factors{
  float cf_ibl_t0 = 1.12437;
  float cf_bl_t0  = 1.04107;
  float cf_l1_t0  = 1.02304; 
}

namespace cuts{
  float pt_cut = 1000; // Select only tracks with pt higher that pt_cut (Expressed in MeV)
  float d0_cut = 1.5;  // Select only tracks with |d0| < 1.5 mm  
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

int main(){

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
  vector<string> fileName = {"/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data16/user.dario.data16_13TeV.00296939.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41620684._000001.pixelClusterNtuple.root"};
  //vector<string> fileName = {"/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00276336.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611513._000001.pixelClusterNtuple.root", "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00276511.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611515._000001.pixelClusterNtuple.root", "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00276954.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611520._000001.pixelClusterNtuple.root", "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00278912.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611524._000001.pixelClusterNtuple.root", "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00279259.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611528._000001.pixelClusterNtuple.root", "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00279279.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611529._000001.pixelClusterNtuple.root"}; 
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
  vector<vector<float>> *v_clu_on_trk_localPhi;
  vector<vector<float>> *v_clu_on_trk_localTheta;
  vector<vector<int>>   *v_clu_on_trk_cSize;

  
  for (Long64_t jentry=0; jentry<n_entries;jentry++) {
    t.fChain->GetEntry(jentry);
    Long64_t ientry = t.LoadTree(jentry);
    if (ientry < 0) break; 
  	  // Reading variables
  	  run_number         =  t.runNumber;
  }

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
    v_clu_on_trk_localPhi   = t.clus_on_trk_localPhi;
    v_clu_on_trk_localTheta = t.clus_on_trk_localTheta;
    v_clu_on_trk_cSize      = t.clus_on_trk_size;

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
	      h_dEdx_IBL_etaM[etaM_index_IBL]->Fill((*v_clu_on_trk_dEdx)[t][c]*factors::cf_ibl_t0);
	      h_dEdx_IBL_module[etaM_index_IBL][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]*factors::cf_ibl_t0); 
	    }
	
	    //Selecting B-layer clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isBlayer){
	      // Filling histograms for the etaM slices
	      h_dEdx_Blayer_etaM[etaM_index_pix]->Fill((*v_clu_on_trk_dEdx)[t][c]*factors::cf_bl_t0);
	      h_dEdx_Blayer_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]*factors::cf_bl_t0); 
	    }

	    //Selecting Layer1 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isLayer1){
	      // Filling histograms for the etaM slices
	      h_dEdx_Layer1_etaM[etaM_index_pix]->Fill((*v_clu_on_trk_dEdx)[t][c]*factors::cf_l1_t0);
	      h_dEdx_Layer1_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]*factors::cf_l1_t0); 
	    }

	    //Selecting Layer2 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isLayer2){
	      // Filling histograms for the etaM slices
	      h_dEdx_Layer2_etaM[etaM_index_pix]->Fill((*v_clu_on_trk_dEdx)[t][c]);
	      h_dEdx_Layer2_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECC D1 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD1){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECC_D1_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
	      h_dEdx_ECC_D1_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECC D2 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD2){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECC_D2_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
	      h_dEdx_ECC_D2_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECC D3 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD3){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECC_D3_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
	      h_dEdx_ECC_D3_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECA D1 clusters
	    if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD1){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECA_D1_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
	      h_dEdx_ECA_D1_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECA D2 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD2){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECA_D2_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
	      h_dEdx_ECA_D2_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting ECA D3 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD3){
	      // Filling histograms for the etaM slices
	      h_dEdx_ECA_D3_etaM[etaM_index_ec]->Fill((*v_clu_on_trk_dEdx)[t][c]);
	      h_dEdx_ECA_D3_module[etaM_index_ec][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }
	  }
	}
      }
    }
  }
  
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
  
  ofile->cd(); 
  
  //app.Run(true); 
  
  return 0; 
}
