//Standard c++ libraries
#include <string>
#include <cmath>
#include <fstream>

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
  vector<int> IBL_etaM = {-10,-9,-8,-7,-6,-5,-4,-3,-2,-1,0,+1,+2,+3,+4,+5,+6,+7,+8,+9};
  vector<int> Blayer_etaM = {-6,-5,-4,-3,-2,-1,+0,+1,+2,+3,+4,+5,+6};
  vector<int> Layer1_etaM = {-6,-5,-4,-3,-2,-1,+0,+1,+2,+3,+4,+5,+6};
  vector<int> Layer2_etaM = {-6,-5,-4,-3,-2,-1,+0,+1,+2,+3,+4,+5,+6};
  vector<int> EC_etaM = {0};
  // Define phi module variables
  vector<int> IBL_phiM = {0,1,2,3,4,5,6,7,8,9,10,11,12,13};
  vector<int> Blayer_phiM = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21};
  vector<int> Layer1_phiM = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37};
  vector<int> Layer2_phiM = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51};
  vector<int> EC_phiM = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47};
}

int main(){

  TApplication app(0,NULL,NULL);
   
  // Decleare the object of the pixelClusterNtuple class
  pixelClusterNtuple t;
  
  //Getting the number of entries in the Tree
  Long64_t n_entries = t.fChain->GetEntriesFast();

  // Reading variables from the three
  int                    run_number; 
  vector<vector<int>>   *v_clu_on_trk_bec;
  vector<vector<int>>   *v_clu_on_trk_layer;
  vector<vector<int>>   *v_clu_on_trk_etaM;
  vector<vector<int>>   *v_clu_on_trk_phiM;
  vector<vector<float>> *v_clu_on_trk_dEdx;
  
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
  TDirectory *dir_etaMod_ECC_D1 = dir_etaMod->mkdir("EndCap_C_D1");
  TDirectory *dir_etaMod_ECC_D2 = dir_etaMod->mkdir("EndCap_C_D2");
  TDirectory *dir_etaMod_ECC_D3 = dir_etaMod->mkdir("EndCap_C_D3");
  TDirectory *dir_etaMod_ECA_D1 = dir_etaMod->mkdir("EndCap_A_D1");
  TDirectory *dir_etaMod_ECA_D2 = dir_etaMod->mkdir("EndCap_A_D2");
  TDirectory *dir_etaMod_ECA_D3 = dir_etaMod->mkdir("EndCap_A_D3");

  /**************** IBL ****************/
  // Decleare histograms for B-layer
  vector<vector<TH1F*>> h_dEdx_IBL_module(detGeo::IBL_etaM.size(), vector<TH1F*>(detGeo::IBL_phiM.size()));
  vector<TH1F*> h_dEdx_IBL_etaM;
  
  // Modules 
  for(int i=0; i<static_cast<int>(detGeo::IBL_etaM.size()); i++){
    for(int j=0; j<static_cast<int>(detGeo::IBL_phiM.size()); j++){
      string h_name = "IBL_dEdx_etaM_" + to_string(detGeo::IBL_etaM[i]) + "_phiM_" + to_string(detGeo::IBL_phiM[j]);
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),100,0,15);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_IBL_module[i][j] = h_tmp; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::IBL_etaM.size()); i++){
    string h_name = "IBL_dEdx_etaM_" + to_string(detGeo::IBL_etaM[i]); 
    TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),100,0,15);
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
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),100,0,15);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_Blayer_module[i][j] = h_tmp; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::Blayer_etaM.size()); i++){
    string h_name = "B_layer_dEdx_etaM_" + to_string(detGeo::Blayer_etaM[i]); 
    TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),100,0,15);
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
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),100,0,15);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_Layer1_module[i][j] = h_tmp; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::Layer1_etaM.size()); i++){
    string h_name = "Layer1_dEdx_etaM_" + to_string(detGeo::Layer1_etaM[i]); 
    TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),100,0,15);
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
      TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),100,0,15);
      h_tmp->SetName(h_name.c_str());
      h_dEdx_Layer2_module[i][j] = h_tmp; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::Layer2_etaM.size()); i++){
    string h_name = "Layer2_dEdx_etaM_" + to_string(detGeo::Layer2_etaM[i]); 
    TH1F *h_tmp = new TH1F(h_name.c_str(),h_name.c_str(),100,0,15);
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
      TH1F *h_tmp_d1 = new TH1F(h_name_d1.c_str(),h_name_d1.c_str(),100,0,15);
      h_tmp_d1->SetName(h_name_d1.c_str());
      h_dEdx_ECC_D1_module[i][j] = h_tmp_d1;
      // D2
      string h_name_d2 = "ECC_D2_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d2 = new TH1F(h_name_d2.c_str(),h_name_d2.c_str(),100,0,15);
      h_tmp_d2->SetName(h_name_d2.c_str());
      h_dEdx_ECC_D2_module[i][j] = h_tmp_d2;
      // D3
      string h_name_d3 = "ECC_D3_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d3 = new TH1F(h_name_d3.c_str(),h_name_d3.c_str(),100,0,15);
      h_tmp_d3->SetName(h_name_d3.c_str());
      h_dEdx_ECC_D3_module[i][j] = h_tmp_d3; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    //D1
    string h_name_d1 = "ECC_D1_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d1 = new TH1F(h_name_d1.c_str(),h_name_d1.c_str(),100,0,15);
    h_dEdx_ECC_D1_etaM.push_back(h_tmp_d1);
    h_tmp_d1->SetName(h_name_d1.c_str());
    //D2
    string h_name_d2 = "ECC_D2_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d2 = new TH1F(h_name_d2.c_str(),h_name_d2.c_str(),100,0,15);
    h_dEdx_ECC_D2_etaM.push_back(h_tmp_d2);
    h_tmp_d2->SetName(h_name_d2.c_str());
    //D3
    string h_name_d3 = "ECC_D3_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d3 = new TH1F(h_name_d3.c_str(),h_name_d3.c_str(),100,0,15);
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
      TH1F *h_tmp_d1 = new TH1F(h_name_d1.c_str(),h_name_d1.c_str(),100,0,15);
      h_tmp_d1->SetName(h_name_d1.c_str());
      h_dEdx_ECA_D1_module[i][j] = h_tmp_d1;
      // D2
      string h_name_d2 = "ECA_D2_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d2 = new TH1F(h_name_d2.c_str(),h_name_d2.c_str(),100,0,15);
      h_tmp_d2->SetName(h_name_d2.c_str());
      h_dEdx_ECA_D2_module[i][j] = h_tmp_d2;
      // D3
      string h_name_d3 = "ECA_D3_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]) + "_phiM_" + to_string(detGeo::EC_phiM[j]);
      TH1F *h_tmp_d3 = new TH1F(h_name_d3.c_str(),h_name_d3.c_str(),100,0,15);
      h_tmp_d3->SetName(h_name_d3.c_str());
      h_dEdx_ECA_D3_module[i][j] = h_tmp_d3; 
    }
  }
  
  // Eta modules slices
  for(int i=0; i<static_cast<int>(detGeo::EC_etaM.size()); i++){
    //D1
    string h_name_d1 = "ECA_D1_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d1 = new TH1F(h_name_d1.c_str(),h_name_d1.c_str(),100,0,15);
    h_dEdx_ECA_D1_etaM.push_back(h_tmp_d1);
    h_tmp_d1->SetName(h_name_d1.c_str());
    //D2
    string h_name_d2 = "ECA_D2_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d2 = new TH1F(h_name_d2.c_str(),h_name_d2.c_str(),100,0,15);
    h_dEdx_ECA_D2_etaM.push_back(h_tmp_d2);
    h_tmp_d2->SetName(h_name_d2.c_str());
    //D3
    string h_name_d3 = "ECA_D3_dEdx_etaM_" + to_string(detGeo::EC_etaM[i]); 
    TH1F *h_tmp_d3 = new TH1F(h_name_d3.c_str(),h_name_d3.c_str(),100,0,15);
    h_dEdx_ECA_D3_etaM.push_back(h_tmp_d3);
    h_tmp_d3->SetName(h_name_d3.c_str());
  }

  
  // Reading data and filling the Histograms
  for (Long64_t jentry=0; jentry<n_entries;jentry++) {
    t.fChain->GetEntry(jentry);
    Long64_t ientry = t.LoadTree(jentry);
    if (ientry < 0) break;
    
    // Reading variables
    v_clu_on_trk_layer =  t.clus_on_trk_layer;
    v_clu_on_trk_dEdx  =  t.clus_on_trk_dEdx;
    v_clu_on_trk_bec   =  t.clus_on_trk_bec; 
    v_clu_on_trk_etaM  =  t.clus_on_trk_eta_module;
    v_clu_on_trk_phiM  =  t.clus_on_trk_phi_module;

    // Loop over the tracks 
    for(int t=0; t< static_cast<int>((*v_clu_on_trk_dEdx).size());t++){
      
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
	      h_dEdx_IBL_etaM[etaM_index_IBL]->Fill((*v_clu_on_trk_dEdx)[t][c]);
	      h_dEdx_IBL_module[etaM_index_IBL][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }
	
	    //Selecting B-layer clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isBlayer){
	      // Filling histograms for the etaM slices
	      h_dEdx_Blayer_etaM[etaM_index_pix]->Fill((*v_clu_on_trk_dEdx)[t][c]);
	      h_dEdx_Blayer_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting Layer1 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isLayer1){
	      // Filling histograms for the etaM slices
	      h_dEdx_Layer1_etaM[etaM_index_pix]->Fill((*v_clu_on_trk_dEdx)[t][c]);
	      h_dEdx_Layer1_module[etaM_index_pix][phiM_index]->Fill((*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting Layer1 clusters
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
    for(int j=0; j<static_cast<int>(detGeo::Layer1_phiM.size()); j++){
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
