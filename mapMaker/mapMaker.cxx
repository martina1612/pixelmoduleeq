// Std c++ libraries
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <numeric> // for std::iota
#include <map>

// ROOT libraries
#include <TApplication.h>
#include <TFile.h>
#include <TH1F.h>
#include <TF1.h>
#include <TKey.h>
#include <TObject.h>
#include "TROOT.h"
#include <TGraphErrors.h>
#include <TVector.h>
#include <TLegend.h>
#include "TCanvas.h"

// ATLAS Style library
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

int main() {

  AtlasStyle(); 
  // Run number
  int run_num = 279279;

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

  // Start Root GUI 
  TApplication app(0,NULL,NULL);
 
  ifstream mpv_file;
  string mpv_file_name = "mpv_file_eta_slices_run_"+to_string(run_num)+".dat";
  mpv_file.open(mpv_file_name);

  
  if (!mpv_file) {
    cerr << "Error: file not found" << endl;
    return 1;
  }

  // Variables in the input file 
  int bec, layerID, etaM, dEdx_N_entries;
  double chi2R, mpv;

  // Vectors to store the data
  vector<int> v_entries_IBL ;
  vector<double> v_chi2R_IBL;
  vector<double> v_mpv_IBL;

  vector<int> v_entries_BL ;
  vector<double> v_chi2R_BL;
  vector<double> v_mpv_BL;

  vector<int> v_entries_L1 ;
  vector<double> v_chi2R_L1;
  vector<double> v_mpv_L1;

    vector<int> v_entries_L2 ;
  vector<double> v_chi2R_L2;
  vector<double> v_mpv_L2;
  
  

  // Reading the variables in the mpv file (per Layer/etaSlice)
  while(mpv_file >> bec >> layerID >> etaM >> dEdx_N_entries >> chi2R >> mpv){

    // Filling IBL informations
    if(bec==detGeo::isBarrel && layerID==detGeo::isIBL){
      v_entries_IBL.push_back(dEdx_N_entries);
      v_chi2R_IBL.push_back(chi2R);
      v_mpv_IBL.push_back(mpv); 
    }

    // Filling BL informations
    if(bec==detGeo::isBarrel && layerID==detGeo::isBlayer){
      v_entries_BL.push_back(dEdx_N_entries);
      v_chi2R_BL.push_back(chi2R);
      v_mpv_BL.push_back(mpv); 
    }

    // Filling L1 informations
    if(bec==detGeo::isBarrel && layerID==detGeo::isLayer1){
      v_entries_L1.push_back(dEdx_N_entries);
      v_chi2R_L1.push_back(chi2R);
      v_mpv_L1.push_back(mpv); 
    }

    // Filling L2 informations
    if(bec==detGeo::isBarrel && layerID==detGeo::isLayer2){
      v_entries_L2.push_back(dEdx_N_entries);
      v_chi2R_L2.push_back(chi2R);
      v_mpv_L2.push_back(mpv); 
    }
    
  }

  // IBL
  // Converting std::vectors to TVectorD
  TVectorD t_etaM_IBL(detGeo::IBL_etaM.size());
  TVectorD t_mpv_IBL(v_mpv_IBL.size());

  for (size_t i = 0; i < v_mpv_IBL.size(); ++i) {
    t_etaM_IBL[i] = detGeo::IBL_etaM[i];
    t_mpv_IBL[i] = v_mpv_IBL[i];
  }
 
  // BL
  // Converting std::vectors to TVectorD
  TVectorD t_etaM_BL(detGeo::Blayer_etaM.size());
  TVectorD t_mpv_BL(v_mpv_BL.size());

  for (size_t i = 0; i < v_mpv_BL.size(); ++i) {
    t_etaM_BL[i] = detGeo::Blayer_etaM[i];
    t_mpv_BL[i] = v_mpv_BL[i];
  }

  // Layer-1
  // Converting std::vectors to TVectorD
  TVectorD t_etaM_L1(detGeo::Layer1_etaM.size());
  TVectorD t_mpv_L1(v_mpv_L1.size());

  for (size_t i = 0; i < v_mpv_L1.size(); ++i) {
    t_etaM_L1[i] = detGeo::Layer1_etaM[i];
    t_mpv_L1[i] = v_mpv_L1[i];
  }

  // Layer-2
  // Creating the TGraph from TVectorD
  TVectorD t_etaM_L2(detGeo::Layer2_etaM.size());
  TVectorD t_mpv_L2(v_mpv_L2.size());

  for (size_t i = 0; i < v_mpv_L2.size(); ++i) {
    t_etaM_L2[i] = detGeo::Layer2_etaM[i];
    t_mpv_L2[i] = v_mpv_L2[i];
  }

  
  TGraph *gr_mpv_IBL = new TGraph(t_etaM_IBL, t_mpv_IBL);
  TGraph *gr_mpv_BL = new TGraph(t_etaM_BL, t_mpv_BL);
  TGraph *gr_mpv_L1 = new TGraph(t_etaM_L1, t_mpv_L1);
  TGraph *gr_mpv_L2 = new TGraph(t_etaM_L2, t_mpv_L2);  

  gr_mpv_BL->GetXaxis()->SetTitle("EtaModule");
  gr_mpv_BL->GetYaxis()->SetTitle("Mpv [a.u]");
  gr_mpv_BL->GetYaxis()->SetRangeUser(0.8,1.5);
  gr_mpv_BL->GetXaxis()->SetRangeUser(-6.5,6.5);
  
  // Imposta colori e stili
  gr_mpv_IBL->SetLineColor(kSpring-7);      // Blu pastello
  gr_mpv_IBL->SetMarkerColor(kSpring-7);
  gr_mpv_IBL->SetMarkerStyle(20);
  
  gr_mpv_BL->SetLineColor(kAzure+1);    // Rosso pastello
  gr_mpv_BL->SetMarkerColor(kAzure+1);
  gr_mpv_BL->SetMarkerStyle(20);
    
  gr_mpv_L1->SetLineColor(kAzure+2);  // Verde pastello
  gr_mpv_L1->SetMarkerColor(kAzure+2);
  gr_mpv_L1->SetMarkerStyle(20);

  gr_mpv_L2->SetLineColor(kAzure+3); // Arancione pastello
  gr_mpv_L2->SetMarkerColor(kAzure+3);
  gr_mpv_L2->SetMarkerStyle(20);

  gr_mpv_BL->Draw("AP");
  gr_mpv_IBL->Draw("P");
  gr_mpv_L1->Draw("P");
  gr_mpv_L2->Draw("P");

  // Create and customize the legend
  TLegend *legend = new TLegend(0.7, 0.7, 0.9, 0.9); // Positioned in the top-right corner
  legend->SetFillStyle(0);          // Transparent background
  legend->SetShadowColor(0); 
  
  // Add entries to the legend
  legend->AddEntry(gr_mpv_IBL, "IBL", "lp");
  legend->AddEntry(gr_mpv_BL, "B-Layer", "lp");
  legend->AddEntry(gr_mpv_L1, "Layer-1", "lp");
  legend->AddEntry(gr_mpv_L2, "Layer-2", "lp");

  // Draw the legend
  legend->Draw();
  
  app.Run(true); 
  
  return 0; 
}
