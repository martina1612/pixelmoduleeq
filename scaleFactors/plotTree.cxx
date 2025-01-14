#include <iostream>
#include <string>
#include <numeric> // for std::iota
#include "TFile.h"
#include "TTree.h"
#include "TApplication.h"
#include "TGraph.h"
#include "Atlas_style.h"
#include "TLegend.h"
#include "TAxis.h"

using namespace std;

namespace detGeo{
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
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "One argument is needed! A root file with dEdx infos must be passed." << std::endl;
    return 1;
  }

  // Filling etaM vectors with the detector values
  // Eta modules
  iota(detGeo::IBL_etaM.begin(),detGeo::IBL_etaM.end(), -10);
  iota(detGeo::Blayer_etaM.begin(),detGeo::Blayer_etaM.end(), -6);
  iota(detGeo::Layer1_etaM.begin(),detGeo::Layer1_etaM.end(), -6);
  iota(detGeo::Layer2_etaM.begin(),detGeo::Layer2_etaM.end(), -6);
  iota(detGeo::EC_etaM.begin(),detGeo::EC_etaM.end(), 0);

  TApplication app(0, NULL, NULL);
  // Applying ATLAS Style
  AtlasStyle(); 
  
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


  // Prepare to plot the results

  vector<TGraph*> gr_sf_IBL;
  vector<TGraph*> gr_sf_BLayer;
  vector<TGraph*> gr_sf_L1;
  vector<TGraph*> gr_sf_ECA1;
  vector<TGraph*> gr_sf_ECA2;
  vector<TGraph*> gr_sf_ECA3;
  vector<TGraph*> gr_sf_ECC1;
  vector<TGraph*> gr_sf_ECC2;
  vector<TGraph*> gr_sf_ECC3;

  
  // Filling TGraph vectors;
  for(int i=0; i<static_cast<int>(detGeo::IBL_etaM.size()); i++){
    int etaM = i-10;
    string gr_name = "IBL_etaM_"+to_string(etaM);
    TGraph *gr_etaM = new TGraph();
    gr_etaM->SetName(gr_name.c_str());
    gr_sf_IBL.push_back(gr_etaM);
  }
  for(int i=0; i<static_cast<int>(detGeo::Blayer_etaM.size()); i++){
    int etaM = i-6;
    string gr_name = "BLayer_etaM_"+to_string(etaM);
    TGraph *gr_etaM = new TGraph();
    gr_etaM->SetName(gr_name.c_str());
    gr_sf_BLayer.push_back(gr_etaM);
  }
  for(int i=0; i<static_cast<int>(detGeo::Layer1_etaM.size()); i++){
    int etaM = i-6;
    string gr_name = "Layer-1_etaM_"+to_string(etaM);
    TGraph *gr_etaM = new TGraph();
    gr_etaM->SetName(gr_name.c_str());
    gr_sf_L1.push_back(gr_etaM);
  }
  
  
  // Loop sui vettori interni di v_sf_IBL
  for (size_t i = 0; i < v_sf_IBL.size(); ++i) {
    for (size_t j = 0; j < v_sf_IBL[i].size(); ++j) {
      gr_sf_IBL[j]->SetPoint(i,v_runNumber[i],v_sf_IBL[i][j]);
    }
  }
  // Loop sui vettori interni di v_sf_BLayer
  for (size_t i = 0; i < v_sf_BLayer.size(); ++i) {
    for (size_t j = 0; j < v_sf_BLayer[i].size(); ++j) {
      gr_sf_BLayer[j]->SetPoint(i,v_runNumber[i],v_sf_BLayer[i][j]);
    }
  }
  // Loop sui vettori interni di v_sf_BLayer
  for (size_t i = 0; i < v_sf_L1.size(); ++i) {
    for (size_t j = 0; j < v_sf_L1[i].size(); ++j) {
      gr_sf_L1[j]->SetPoint(i,v_runNumber[i],v_sf_L1[i][j]);
    }
  }


  //Plotting eta module slice 0 trend for data16 and data17
  gr_sf_IBL[10]->SetMarkerColor(kAzure+3);
  gr_sf_BLayer[6]->SetMarkerColor(kAzure+1);
  gr_sf_L1[6]->SetMarkerColor(kAzure+6);  

  gr_sf_IBL[10]->GetXaxis()->SetTitle("Run Number");
  gr_sf_IBL[10]->GetYaxis()->SetTitle("Scale Factor");

  TLegend *legend = new TLegend(0.2,0.7,0.4,0.9);
  legend->AddEntry(gr_sf_IBL[10], "IBL etaM=0", "p");
  legend->AddEntry(gr_sf_BLayer[6], "B-Layer etaM=0", "p");
  legend->AddEntry(gr_sf_L1[6], "Layer-1 etaM=0", "p"); 

  gr_sf_IBL[10]->Draw("AP");
  gr_sf_BLayer[6]->Draw("P");
  gr_sf_L1[6]->Draw("P");
  legend->Draw(); 

  
  app.Run(true); 
  

  return 0;
}
