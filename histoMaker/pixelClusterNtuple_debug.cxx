//Standard c++ libraries
#include <string>
#include <cmath>
#include <fstream>

//ROOT libraries
#include "TROOT.h"
#include "TSystem.h"
#include "TFile.h"
#include "TFile.h"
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

//Class of the TTree
#include "pixelClusterNtuple.h"

using namespace std;

int main(){

  TApplication app(0,NULL,NULL);
  
  // Decleare the object of the pixelClusterNtuple class
  pixelClusterNtuple t;
  
  //Getting the number of entries in the Tree
  Long64_t n_entries = t.fChain->GetEntriesFast();

  // Declare histograms for plots 
  TH1F *h_mu = new TH1F("h_mu","h_mu",101,-0.5,100.5);
  TH1F *h_d0 = new TH1F("h_d0","h_d0",100,-3.5,3.5);
  TH1F *h_clu_on_trk_charge = new TH1F("h_clu_trk_charge","h_clu_trk_charge",100,0,12e6);
  TH1F *h_clu_on_trk_layer = new TH1F("h_clu_trk_layer","h_clu_trk_layer",4,0,4);
  TH1F *h_clu_on_trk_dEdx = new TH1F("h_clu_trk_dEdx","h_clu_trk_dEdx",1000,-400,600);
  TH1F *h_clu_on_trk_etaM = new TH1F("h_clu_trk_etaM","h_clu_trk_etaM",21,-10,10);
  TH1F *h_clu_on_trk_phiM = new TH1F("h_clu_trk_phiM","h_clu_trk_phiM",55,0,55);
  TH1F *h_clu_on_trk_bec = new TH1F("h_clu_trk_bec","h_clu_trk_bec",7,-3.5,3.5);
  TH1F *h_clu_on_trk_localTheta = new TH1F("h_clu_trk_localTheta","h_clu_trk_localTheta",50,-5,5);
  TH1F *h_clu_on_trk_localPhi = new TH1F("h_clu_trk_localPhi","h_clu_trk_localPhi",50,-5,5);
  TH1F *h_clu_on_trk_alpha = new TH1F("h_clu_trk_alpha","h_clu_trk_alpha",100,0,2.5);

  //Correlation plots
  TH2F *h_clu_charge_dEdx = new TH2F("h_clu_charge_dEdx","h_clu_charge_dEdx",100,0,12e6,600,0,600);
  TH2F *h_clu_theta_dEdx = new TH2F("h_clu_theta_dEdx","h_clu_theta_dEdx",50,-5,5,1000,-400,600);
  TH2F *h_clu_phi_dEdx = new TH2F("h_clu_phi_dEdx","h_clu_phi_dEdx",50,-5,5,1000,-400,600);
  TH2F *h_clu_size_dEdx = new TH2F("h_clu_size_dEdx","h_clu_size_dEdx",400,0,400,1000,-400,600);
  TH2F *h_clu_alpha_dEdx = new TH2F("h_clu_alpha_dEdx","h_clu_alpha_dEdx",100,0,2.5,1000,-400,600);  
  

  // Reading variables from the three
  double v_mu = 0;
  vector<float> *v_track_d0;
  vector<vector<float>> *v_clu_on_trk_charge;
  vector<vector<int>>   *v_clu_on_trk_bec;
  vector<vector<int>>   *v_clu_on_trk_layer;
  vector<vector<int>>   *v_clu_on_trk_etaM;
  vector<vector<int>>   *v_clu_on_trk_phiM;
  vector<vector<float>> *v_clu_on_trk_dEdx;
  vector<vector<float>> *v_clu_on_trk_localPhi;
  vector<vector<float>> *v_clu_on_trk_localTheta;
  vector<vector<int>> *v_clu_on_trk_cSize;
  
  for (Long64_t jentry=0; jentry<n_entries;jentry++) {
    t.fChain->GetEntry(jentry);
    Long64_t ientry = t.LoadTree(jentry);
    if (ientry < 0) break;
    // Filling <mu> histogram
    v_mu = t.mu;
    h_mu->Fill(v_mu);

    // Reading variables
    v_track_d0 =          t.track_d0;
    v_clu_on_trk_charge = t.clus_on_trk_charge;
    v_clu_on_trk_layer =  t.clus_on_trk_layer;
    v_clu_on_trk_dEdx =   t.clus_on_trk_dEdx;
    v_clu_on_trk_bec =    t.clus_on_trk_bec; 
    v_clu_on_trk_etaM =   t.clus_on_trk_eta_module;
    v_clu_on_trk_phiM =   t.clus_on_trk_phi_module;
    v_clu_on_trk_localPhi = t.clus_on_trk_localPhi;
    v_clu_on_trk_localTheta = t.clus_on_trk_localTheta;
    v_clu_on_trk_cSize = t.clus_on_trk_size;

    // Loop over the tracks 
    for(int t=0; t< static_cast<int>((*v_clu_on_trk_charge).size());t++){
      // Reading tracks variables and filling histograms
      h_d0->Fill((*v_track_d0)[t]);
      
      // Loop over the clusters
      for(int c=0; c< static_cast<int>((*v_clu_on_trk_charge)[t].size());c++){

	// Reading cluster-level variables and filling histograms
	h_clu_on_trk_charge->Fill((*v_clu_on_trk_charge)[t][c]);
	h_clu_on_trk_layer->Fill((*v_clu_on_trk_layer)[t][c]);
	h_clu_on_trk_dEdx->Fill((* v_clu_on_trk_dEdx)[t][c]);
	h_clu_on_trk_etaM->Fill((*v_clu_on_trk_etaM)[t][c]);
	h_clu_on_trk_phiM->Fill((*v_clu_on_trk_phiM)[t][c]);
	h_clu_on_trk_bec->Fill((*v_clu_on_trk_bec)[t][c]);
	h_clu_on_trk_localTheta->Fill((*v_clu_on_trk_localTheta)[t][c]);
	h_clu_on_trk_localPhi->Fill((*v_clu_on_trk_localPhi)[t][c]);

	//Correlation plots
	h_clu_charge_dEdx->Fill((*v_clu_on_trk_charge)[t][c],abs( (*v_clu_on_trk_dEdx)[t][c]));
	h_clu_theta_dEdx->Fill((*v_clu_on_trk_localTheta)[t][c],(*v_clu_on_trk_dEdx)[t][c]);
	h_clu_phi_dEdx->Fill((*v_clu_on_trk_localPhi)[t][c],(*v_clu_on_trk_dEdx)[t][c]);
	h_clu_size_dEdx->Fill((*v_clu_on_trk_cSize)[t][c],abs((*v_clu_on_trk_dEdx)[t][c]));

	float hot_Alpha=atan(sqrt(tan((*v_clu_on_trk_localPhi)[t][c])*tan((*v_clu_on_trk_localPhi)[t][c])+tan((*v_clu_on_trk_localTheta)[t][c])*tan((*v_clu_on_trk_localTheta)[t][c])));

	h_clu_on_trk_alpha->Fill(hot_Alpha);
	h_clu_alpha_dEdx->Fill(hot_Alpha,(*v_clu_on_trk_dEdx)[t][c]);

      }
    }
  }

  h_clu_alpha_dEdx->Draw("colz");

  
  h_clu_alpha_dEdx->GetXaxis()->SetTitle("Hot Alpha");
  h_clu_alpha_dEdx->GetYaxis()->SetTitle("Cluster dE/dx");
  h_clu_alpha_dEdx->GetYaxis()->SetTitleSize(0.045);
  h_clu_alpha_dEdx->GetXaxis()->SetTitleSize(0.045);
  h_clu_alpha_dEdx->GetYaxis()->SetTitleOffset(1);
  h_clu_alpha_dEdx->GetYaxis()->SetLabelSize(0.045);
  h_clu_alpha_dEdx->GetZaxis()->SetLabelSize(0.045);
  h_clu_alpha_dEdx->GetXaxis()->SetLabelSize(0.045);
  
  app.Run(true); 
  
  return 0; 
}
