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
#include "TLegend.h"
#include "TProfile.h"
#include "Atlas_style.h"
#include "TPad.h"

//Class of the TTree
#include "pixelClusterNtuple.h"

using namespace std;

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

  
  //Atlas Style for the plots
  AtlasStyle(); 
  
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
   
  // Decleare the object of the pixelClusterNtuple class
  vector<string> fileName = {"/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data16/user.dario.data16_13TeV.00296939.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41620684._000001.pixelClusterNtuple.root"};
  //vector<string> fileName = {"/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00276336.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611513._000001.pixelClusterNtuple.root", "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00276511.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611515._000001.pixelClusterNtuple.root", "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00276954.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611520._000001.pixelClusterNtuple.root", "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00278912.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611524._000001.pixelClusterNtuple.root", "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00279259.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611528._000001.pixelClusterNtuple.root", "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data15/user.dario.data15_13TeV.00279279.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41611529._000001.pixelClusterNtuple.root"}; 
  
  TTree *PixelTree = nullptr;  
  pixelClusterNtuple t(PixelTree,fileName);

  // Decleare histograms of cluster dEdx
  string charge_2D_name_IBL = "Clust_on_trk_charge_IBL"; 
  TH2D *charge_2D_IBL = new TH2D(charge_2D_name_IBL.c_str(),charge_2D_name_IBL.c_str(),30, -3, 3, 100, 0, 200e3);

  string charge_2D_name_BL = "Clust_on_trk_charge_BL"; 
  TH2D *charge_2D_BL = new TH2D(charge_2D_name_BL.c_str(),charge_2D_name_BL.c_str(),30, -3, 3, 100, 0, 200e3);

  string charge_2D_name_L1 = "Clust_on_trk_charge_L1"; 
  TH2D *charge_2D_L1 = new TH2D(charge_2D_name_L1.c_str(),charge_2D_name_L1.c_str(),30, -3, 3, 100, 0, 200e3);

  string charge_2D_name_L2 = "Clust_on_trk_charge_L2"; 
  TH2D *charge_2D_L2 = new TH2D(charge_2D_name_L2.c_str(),charge_2D_name_L2.c_str(),30, -3, 3, 100, 0, 200e3);

  
  // Decleare histograms of cluster dEdx
  string dEdx_2D_name_IBL = "Clust_on_trk_dEdx_IBL"; 
  TH2D *dEdx_2D_IBL = new TH2D(dEdx_2D_name_IBL.c_str(),dEdx_2D_name_IBL.c_str(),30, -3, 3, 100, 0, 20);

  string dEdx_2D_name_BL = "Clust_on_trk_dEdx_BL"; 
  TH2D *dEdx_2D_BL = new TH2D(dEdx_2D_name_BL.c_str(),dEdx_2D_name_BL.c_str(),30, -3, 3, 100, 0, 20);

  string dEdx_2D_name_L1 = "Clust_on_trk_dEdx_L1"; 
  TH2D *dEdx_2D_L1 = new TH2D(dEdx_2D_name_L1.c_str(),dEdx_2D_name_L1.c_str(),30, -3, 3, 100, 0, 20);

  string dEdx_2D_name_L2 = "Clust_on_trk_dEdx_L2"; 
  TH2D *dEdx_2D_L2 = new TH2D(dEdx_2D_name_L2.c_str(),dEdx_2D_name_L2.c_str(),30, -3, 3, 100, 0, 20);
  
  // Getting the number of entries in the Tree
  Long64_t n_entries = t.fChain->GetEntriesFast();

  // Reading variables from the three
  int                    run_number;
  vector<float>         *v_track_d0;
  vector<float>         *v_track_pt;
  vector<float>         *v_track_eta;
  vector<vector<int>>   *v_clu_on_trk_bec;
  vector<vector<int>>   *v_clu_on_trk_layer;
  vector<vector<int>>   *v_clu_on_trk_etaM;
  vector<vector<int>>   *v_clu_on_trk_phiM;
  vector<vector<float>> *v_clu_on_trk_dEdx;
  vector<vector<float>> *v_clu_on_trk_localPhi;
  vector<vector<float>> *v_clu_on_trk_localTheta;
  vector<vector<int>>   *v_clu_on_trk_cSize;
  vector<vector<float>> *v_clu_on_trk_charge;
  
  // Reading data and filling the Histograms
  for (Long64_t jentry=0; jentry<n_entries;jentry++) {
    t.fChain->GetEntry(jentry);
    Long64_t ientry = t.LoadTree(jentry);
    if (ientry < 0) break;

    run_number         =  t.runNumber; 
    // Reading variables
    v_track_d0              = t.track_d0;
    v_track_pt              = t.track_pt;
    v_track_eta             = t.track_eta;
    v_clu_on_trk_layer      = t.clus_on_trk_layer;
    v_clu_on_trk_dEdx       = t.clus_on_trk_dEdx;
    v_clu_on_trk_bec        = t.clus_on_trk_bec; 
    v_clu_on_trk_etaM       = t.clus_on_trk_eta_module;
    v_clu_on_trk_phiM       = t.clus_on_trk_phi_module;
    v_clu_on_trk_localPhi   = t.clus_on_trk_localPhi;
    v_clu_on_trk_localTheta = t.clus_on_trk_localTheta;
    v_clu_on_trk_cSize      = t.clus_on_trk_size;
    v_clu_on_trk_charge     = t.clus_on_trk_charge;
    

    // Loop over the tracks 
    for(int t=0; t< static_cast<int>((*v_clu_on_trk_charge).size());t++){

      // Selecting good tracks base on pt and d0 cuts as defined in namespace cuts
      float track_d0_val = (*v_track_d0)[t];
      float track_pt_val = (*v_track_pt)[t];
      float track_eta_val = (*v_track_eta)[t];
	    
      if(abs(track_d0_val) < cuts::d0_cut && track_pt_val > cuts::pt_cut) {
      
	// Loop over the clusters
	for(int c=0; c< static_cast<int>((*v_clu_on_trk_charge)[t].size());c++){
	  
	  if( (*v_clu_on_trk_charge)[t][c] >= 0){  

	    //Selecting IBL clusters
	    if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isIBL){
	      // Filling histograms the cluster charge
	      charge_2D_IBL->Fill(track_eta_val,  (*v_clu_on_trk_charge)[t][c]);
	      dEdx_2D_IBL->Fill(track_eta_val,  (*v_clu_on_trk_dEdx)[t][c]); 
	    }
	
	    //Selecting B-layer clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isBlayer){
	      // Filling histograms the cluster charge
	      charge_2D_BL->Fill(track_eta_val,  (*v_clu_on_trk_charge)[t][c]);
	      dEdx_2D_BL->Fill(track_eta_val,  (*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting Layer1 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isLayer1){
	      // Filling histograms the cluster charge
	      charge_2D_L1->Fill(track_eta_val,  (*v_clu_on_trk_charge)[t][c]);
	      dEdx_2D_L1->Fill(track_eta_val,  (*v_clu_on_trk_dEdx)[t][c]); 
	    }

	    //Selecting Layer2 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isBarrel && (*v_clu_on_trk_layer)[t][c]==detGeo::isLayer2){
	      // Filling histograms the cluster charge
	      charge_2D_L2->Fill(track_eta_val,  (*v_clu_on_trk_charge)[t][c]);
	      dEdx_2D_L2->Fill(track_eta_val,  (*v_clu_on_trk_dEdx)[t][c]); 
	    }	    
	  }
	}
      }
    }
  }


  
  // Plotting Charge 2D and profiles
  TCanvas *c_2D_map_charge = new TCanvas();
  c_2D_map_charge->Divide(2,2); 
  c_2D_map_charge->cd(1);
  charge_2D_IBL->SetStats(0);
  charge_2D_IBL->GetYaxis()->SetTitle("Cluster charge IBL [e]");
  charge_2D_IBL->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_IBL->Draw("colz");
  
  c_2D_map_charge->cd(2);
  charge_2D_BL->SetStats(0);
  charge_2D_BL->GetYaxis()->SetTitle("Cluster charge B-Layer [e]");
  charge_2D_BL->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_BL->Draw("colz");

  c_2D_map_charge->cd(3);
  charge_2D_L1->SetStats(0);
  charge_2D_L1->GetYaxis()->SetTitle("Cluster charge Layer-1 [e]");
  charge_2D_L1->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_L1->Draw("colz");

  c_2D_map_charge->cd(4);
  charge_2D_L2->SetStats(0);
  charge_2D_L2->GetYaxis()->SetTitle("Cluster charge Layer-2 [e]");
  charge_2D_L2->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_L2->Draw("colz");


  //Atlas Style for the plots
  AtlasStyle(); 
  
  // Creazione dei profili
  TProfile *charge_profile_IBL = charge_2D_IBL->ProfileX("charge_profile_IBL");
  TProfile *charge_profile_BL  = charge_2D_BL->ProfileX("charge_profile_BL");
  TProfile *charge_profile_L1  = charge_2D_L1->ProfileX("charge_profile_L1");
  TProfile *charge_profile_L2  = charge_2D_L2->ProfileX("charge_profile_L2");
  
  // Assegnazione colori
  charge_profile_IBL->SetLineColor(kSpring-7);
  charge_profile_IBL->SetMarkerColor(kSpring-7);
  charge_profile_BL->SetLineColor(kAzure+1);
  charge_profile_BL->SetMarkerColor(kAzure+1);
  charge_profile_L1->SetLineColor(kAzure+2);
  charge_profile_L1->SetMarkerColor(kAzure+2);
  charge_profile_L2->SetLineColor(kAzure+3);
  charge_profile_L2->SetMarkerColor(kAzure+3);

  // Creazione del canvas e disegno dei profili
  TCanvas *c_charge_profiles = new TCanvas("c_charge_profiles", "Charge_Profiles", 800, 600);
  c_charge_profiles->cd(); 
  
  charge_profile_IBL->SetTitle("Cluster dE Profiles; track_eta; cluster_charge [e]");
  charge_profile_IBL->Draw(); // Disegna il primo profilo
  
  charge_profile_BL->Draw("SAME"); // Disegna gli altri profili nello stesso canvas
  charge_profile_L1->Draw("SAME");
  charge_profile_L2->Draw("SAME");

  // Creazione della legenda
  TLegend *legend = new TLegend(0.7, 0.7, 0.9, 0.9); // Posizione della legenda
  legend->AddEntry(charge_profile_IBL, "IBL", "lp");
  legend->AddEntry(charge_profile_BL, "B-Layer", "lp");
  legend->AddEntry(charge_profile_L1, "Layer 1", "lp");
  legend->AddEntry(charge_profile_L2, "Layer 2", "lp");
  legend->SetShadowColor(0);
  legend->SetLineColor(kWhite); 
  legend->Draw();

  
  /*************************************************************/
  TCanvas *c_2D_map_dEdx_single = new TCanvas(); 
  c_2D_map_dEdx_single->cd(1);
  dEdx_2D_IBL->SetStats(0);
  dEdx_2D_IBL->GetYaxis()->SetTitle("Cluster dEdx IBL [a.u.]");
  dEdx_2D_IBL->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_IBL->Draw("colz");

  
  // Plotting dEdx 2D and pofiles  
  TCanvas *c_2D_map_dEdx = new TCanvas();
  c_2D_map_dEdx->Divide(2,2); 
  c_2D_map_dEdx->cd(1);
  dEdx_2D_IBL->SetStats(0);
  dEdx_2D_IBL->GetYaxis()->SetTitle("Cluster dEdx IBL [a.u.]");
  dEdx_2D_IBL->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_IBL->Draw("colz");
  
  c_2D_map_dEdx->cd(2);
  dEdx_2D_BL->SetStats(0);
  dEdx_2D_BL->GetYaxis()->SetTitle("Cluster dEdx B-Layer [a.u.]");
  dEdx_2D_BL->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_BL->Draw("colz");

  c_2D_map_dEdx->cd(3);
  dEdx_2D_L1->SetStats(0);
  dEdx_2D_L1->GetYaxis()->SetTitle("Cluster dEdx Layer-1 [a.u.]");
  dEdx_2D_L1->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_L1->Draw("colz");

  c_2D_map_dEdx->cd(4);
  dEdx_2D_L2->SetStats(0);
  dEdx_2D_L2->GetYaxis()->SetTitle("Cluster dEdx Layer-2 [a.u.]");
  dEdx_2D_L2->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_L2->Draw("colz");
  
  // Creazione dei profili
  TProfile *dEdx_profile_IBL = dEdx_2D_IBL->ProfileX("dEdx_profile_IBL");
  TProfile *dEdx_profile_BL  = dEdx_2D_BL->ProfileX("dEdx_profile_BL");
  TProfile *dEdx_profile_L1  = dEdx_2D_L1->ProfileX("dEdx_profile_L1");
  TProfile *dEdx_profile_L2  = dEdx_2D_L2->ProfileX("dEdx_profile_L2");

  
  // Assegnazione colori
  dEdx_profile_IBL->SetLineColor(kSpring-7);
  dEdx_profile_IBL->SetMarkerColor(kSpring-7);
  dEdx_profile_BL->SetLineColor(kAzure+1);
  dEdx_profile_BL->SetMarkerColor(kAzure+1);
  dEdx_profile_L1->SetLineColor(kAzure+2);
  dEdx_profile_L1->SetMarkerColor(kAzure+2);
  dEdx_profile_L2->SetLineColor(kAzure+3);
  dEdx_profile_L2->SetMarkerColor(kAzure+3);

  // Creazione del canvas e disegno dei profili
  TCanvas *c_dEdx_profiles = new TCanvas("c_dEdx_profiles", "DEdx_Profiles", 800, 600);
  c_dEdx_profiles->cd(); 
  
  dEdx_profile_IBL->SetTitle("Cluster dEdx profiles; track_eta; cluster_dEdx [a.u.]");
  dEdx_profile_IBL->GetYaxis()->SetRangeUser(0.8,1.7); 
  dEdx_profile_IBL->Draw(); // Disegna il primo profilo
  
  dEdx_profile_BL->Draw("SAME"); // Disegna gli altri profili nello stesso canvas
  dEdx_profile_L1->Draw("SAME");
  dEdx_profile_L2->Draw("SAME");

  legend->Draw();


  /*************************************************************************************/
  
  // Calculate the correction factor for equalize all the layer at t0. All are scaled to layer 2
  // dEdx

  float sf_IBL_dEdx, sf_BL_dEdx, sf_L1_dEdx ;
  int sf_L2_dEdx = 1 ; 

  int bin_0_L2_dEdx = dEdx_profile_L2->FindBin(0);
  int bin_0_L1_dEdx = dEdx_profile_L1->FindBin(0);
  int bin_0_BL_dEdx = dEdx_profile_BL->FindBin(0);
  int bin_0_IBL_dEdx = dEdx_profile_IBL->FindBin(0);

  //cout << bin_0_L2_dEdx << " " << bin_0_L1_dEdx << " " << bin_0_BL_dEdx << " " << bin_0_IBL_dEdx << endl; 

  sf_IBL_dEdx = dEdx_profile_L2->GetBinContent(bin_0_L2_dEdx)/dEdx_profile_IBL->GetBinContent(bin_0_IBL_dEdx);
  sf_BL_dEdx = dEdx_profile_L2->GetBinContent(bin_0_L2_dEdx)/dEdx_profile_BL->GetBinContent(bin_0_BL_dEdx);
  sf_L1_dEdx = dEdx_profile_L2->GetBinContent(bin_0_L2_dEdx)/dEdx_profile_L1->GetBinContent(bin_0_L1_dEdx);
  
  cout << sf_IBL_dEdx << " " << sf_BL_dEdx << " " << sf_L1_dEdx << endl; 

  // Clona i profili originali per mantenere gli originali invariati
  TProfile *scaled_profile_IBL_dEdx = (TProfile*)dEdx_profile_IBL->Clone("Scaled_dEdx_profile_IBL");
  TProfile *scaled_profile_BL_dEdx  = (TProfile*)dEdx_profile_BL->Clone("Scaled_dEdx_profile_BL");
  TProfile *scaled_profile_L1_dEdx  = (TProfile*)dEdx_profile_L1->Clone("Scaled_dEdx_profile_L1");
  TProfile *scaled_profile_L2_dEdx  = (TProfile*)dEdx_profile_L2->Clone("Scaled_dEdx_profile_L2");

  // Scala i profili clonati
  scaled_profile_IBL_dEdx->Scale(sf_IBL_dEdx);
  scaled_profile_BL_dEdx->Scale(sf_BL_dEdx);
  scaled_profile_L1_dEdx->Scale(sf_L1_dEdx);
  scaled_profile_L2_dEdx->Scale(sf_L2_dEdx);

  // Crea un canvas per disegnare i profili scalati
  TCanvas *c_scaled_dEdx = new TCanvas("c_scaled_dEdx", "Scaled dEdx Profiles", 800, 600);
  c_scaled_dEdx->cd(); 
 
  // Disegna i profili scalati
  scaled_profile_IBL_dEdx->SetLineColor(kSpring-7);
  scaled_profile_IBL_dEdx->SetLineColor(kSpring-7);
  scaled_profile_BL_dEdx->SetLineColor(kAzure+1);
  scaled_profile_BL_dEdx->SetLineColor(kAzure+1);
  scaled_profile_L1_dEdx->SetLineColor(kAzure+2);
  scaled_profile_L1_dEdx->SetLineColor(kAzure+2);
  scaled_profile_L2_dEdx->SetLineColor(kAzure+3);
  scaled_profile_L2_dEdx->SetLineColor(kAzure+3);
 
  scaled_profile_IBL_dEdx->Draw();  // Disegna il primo profilo
  scaled_profile_BL_dEdx->Draw("SAME");  // Disegna sopra il precedente
  scaled_profile_L1_dEdx->Draw("SAME");
  scaled_profile_L2_dEdx->Draw("SAME");

  legend->Draw();

  // Charge 
  float sf_IBL_charge, sf_BL_charge, sf_L1_charge ;
  int sf_L2_charge = 1 ; 

  int bin_0_L2_charge = charge_profile_L2->FindBin(0);
  int bin_0_L1_charge = charge_profile_L1->FindBin(0);
  int bin_0_BL_charge = charge_profile_BL->FindBin(0);
  int bin_0_IBL_charge = charge_profile_IBL->FindBin(0);

  //cout << bin_0_L2_charge << " " << bin_0_L1_charge << " " << bin_0_BL_charge << " " << bin_0_IBL_charge << endl; 

  sf_IBL_charge = charge_profile_L2->GetBinContent(bin_0_L2_charge)/charge_profile_IBL->GetBinContent(bin_0_IBL_charge);
  sf_BL_charge = charge_profile_L2->GetBinContent(bin_0_L2_charge)/charge_profile_BL->GetBinContent(bin_0_BL_charge);
  sf_L1_charge = charge_profile_L2->GetBinContent(bin_0_L2_charge)/charge_profile_L1->GetBinContent(bin_0_L1_charge);
  
  cout << sf_IBL_charge << " " << sf_BL_charge << " " << sf_L1_charge << endl; 

  // Clona i profili originali per mantenere gli originali invariati
  TProfile *scaled_profile_IBL_charge = (TProfile*)charge_profile_IBL->Clone("Scaled_charge_profile_IBL");
  TProfile *scaled_profile_BL_charge  = (TProfile*)charge_profile_BL->Clone("Scaled_charge_profile_BL");
  TProfile *scaled_profile_L1_charge  = (TProfile*)charge_profile_L1->Clone("Scaled_charge_profile_L1");
  TProfile *scaled_profile_L2_charge  = (TProfile*)charge_profile_L2->Clone("Scaled_charge_profile_L2");

  // Scala i profili clonati
  scaled_profile_IBL_charge->Scale(sf_IBL_charge);
  scaled_profile_BL_charge->Scale(sf_BL_charge);
  scaled_profile_L1_charge->Scale(sf_L1_charge);
  scaled_profile_L2_charge->Scale(sf_L2_charge);

  // Crea un canvas per disegnare i profili scalati
  TCanvas *c_scaled_charge = new TCanvas("c_scaled_charge", "Scaled charge Profiles", 800, 600);
  c_scaled_charge->cd(); 
 
  // Disegna i profili scalati
  scaled_profile_IBL_charge->SetLineColor(kSpring-7);
  scaled_profile_IBL_charge->SetLineColor(kSpring-7);
  scaled_profile_BL_charge->SetLineColor(kAzure+1);
  scaled_profile_BL_charge->SetLineColor(kAzure+1);
  scaled_profile_L1_charge->SetLineColor(kAzure+2);
  scaled_profile_L1_charge->SetLineColor(kAzure+2);
  scaled_profile_L2_charge->SetLineColor(kAzure+3);
  scaled_profile_L2_charge->SetLineColor(kAzure+3);
 
  scaled_profile_IBL_charge->Draw();  // Disegna il primo profilo
  scaled_profile_BL_charge->Draw("SAME");  // Disegna sopra il precedente
  scaled_profile_L1_charge->Draw("SAME");
  scaled_profile_L2_charge->Draw("SAME");

  legend->Draw();

  
  
 app.Run(true); 
  
 return 0; 
}
