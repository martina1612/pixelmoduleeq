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
#include "TRatioPlot.h"
#include "TGraphErrors.h"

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
  vector<string> fileName = {"/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data16/user.dario.data16_13TeV.00298609.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41620692._000001.pixelClusterNtuple.root","/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data16/user.dario.data16_13TeV.00298633.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41620693._000001.pixelClusterNtuple.root","/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/data16/user.dario.data16_13TeV.00298687.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta91.v00_pixelClusterNtuple.root/user.dario.41620694._000001.pixelClusterNtuple.root"};
  
  TTree *PixelTree = nullptr;  
  pixelClusterNtuple t(PixelTree,fileName);

  // Decleare histograms of cluster dEdx
  // Barrel Layers
  
  string charge_2D_name_IBL = "Clust_on_trk_charge_IBL"; 
  TH2D *charge_2D_IBL = new TH2D(charge_2D_name_IBL.c_str(),charge_2D_name_IBL.c_str(),65, -3.0, 3.0, 100, 0, 200e3);

  string charge_2D_name_BL = "Clust_on_trk_charge_BL"; 
  TH2D *charge_2D_BL = new TH2D(charge_2D_name_BL.c_str(),charge_2D_name_BL.c_str(),65, -3.0, 3.0, 100, 0, 200e3);

  string charge_2D_name_L1 = "Clust_on_trk_charge_L1"; 
  TH2D *charge_2D_L1 = new TH2D(charge_2D_name_L1.c_str(),charge_2D_name_L1.c_str(),65, -3.0, 3.0, 100, 0, 200e3);

  string charge_2D_name_L2 = "Clust_on_trk_charge_L2"; 
  TH2D *charge_2D_L2 = new TH2D(charge_2D_name_L2.c_str(),charge_2D_name_L2.c_str(),65, -3.0, 3.0, 100, 0, 200e3);

  // EndCap C
  string charge_2D_name_ECC_D1 = "Clust_on_trk_charge_ECC_D1"; 
  TH2D *charge_2D_ECC_D1 = new TH2D(charge_2D_name_ECC_D1.c_str(),charge_2D_name_ECC_D1.c_str(),65, -3.0, 3.0, 100, 0, 200e3);

  string charge_2D_name_ECC_D2 = "Clust_on_trk_charge_ECC_D2"; 
  TH2D *charge_2D_ECC_D2 = new TH2D(charge_2D_name_ECC_D2.c_str(),charge_2D_name_ECC_D2.c_str(),65, -3.0, 3.0, 100, 0, 200e3);

  string charge_2D_name_ECC_D3 = "Clust_on_trk_charge_ECC_D3"; 
  TH2D *charge_2D_ECC_D3 = new TH2D(charge_2D_name_ECC_D3.c_str(),charge_2D_name_ECC_D3.c_str(),65, -3.0, 3.0, 100, 0, 200e3);

  // EndCap A
  string charge_2D_name_ECA_D1 = "Clust_on_trk_charge_ECA_D1"; 
  TH2D *charge_2D_ECA_D1 = new TH2D(charge_2D_name_ECA_D1.c_str(),charge_2D_name_ECA_D1.c_str(),65, -3.0, 3.0, 100, 0, 200e3);

  string charge_2D_name_ECA_D2 = "Clust_on_trk_charge_ECA_D2"; 
  TH2D *charge_2D_ECA_D2 = new TH2D(charge_2D_name_ECA_D2.c_str(),charge_2D_name_ECA_D2.c_str(),65, -3.0, 3.0, 100, 0, 200e3);

  string charge_2D_name_ECA_D3 = "Clust_on_trk_charge_ECA_D3"; 
  TH2D *charge_2D_ECA_D3 = new TH2D(charge_2D_name_ECA_D3.c_str(),charge_2D_name_ECA_D3.c_str(),65, -3.0, 3.0, 100, 0, 200e3);

  
  // Decleare histograms of cluster dEdx
  //  Barrel Layers
  string dEdx_2D_name_IBL = "Clust_on_trk_dEdx_IBL"; 
  TH2D *dEdx_2D_IBL = new TH2D(dEdx_2D_name_IBL.c_str(),dEdx_2D_name_IBL.c_str(),100, -3.0, 3.0, 400, 0, 30);

  string dEdx_2D_name_BL = "Clust_on_trk_dEdx_BL"; 
  TH2D *dEdx_2D_BL = new TH2D(dEdx_2D_name_BL.c_str(),dEdx_2D_name_BL.c_str(),100, -3.0, 3.0, 400, 0, 30);

  string dEdx_2D_name_L1 = "Clust_on_trk_dEdx_L1"; 
  TH2D *dEdx_2D_L1 = new TH2D(dEdx_2D_name_L1.c_str(),dEdx_2D_name_L1.c_str(),100, -3.0, 3.0, 400, 0, 30);

  string dEdx_2D_name_L2 = "Clust_on_trk_dEdx_L2"; 
  TH2D *dEdx_2D_L2 = new TH2D(dEdx_2D_name_L2.c_str(),dEdx_2D_name_L2.c_str(),100, -3.0, 3.0, 400, 0, 30);

  // EndCap C
  string dEdx_2D_name_ECC_D1 = "Clust_on_trk_dEdx_ECC_D1"; 
  TH2D *dEdx_2D_ECC_D1 = new TH2D(dEdx_2D_name_ECC_D1.c_str(),dEdx_2D_name_ECC_D1.c_str(),100, -3.0, 3.0, 400, 0, 30);

  string dEdx_2D_name_ECC_D2 = "Clust_on_trk_dEdx_ECC_D2"; 
  TH2D *dEdx_2D_ECC_D2 = new TH2D(dEdx_2D_name_ECC_D2.c_str(),dEdx_2D_name_ECC_D2.c_str(),100, -3.0, 3.0, 400, 0, 30);

  string dEdx_2D_name_ECC_D3 = "Clust_on_trk_dEdx_ECC_D3"; 
  TH2D *dEdx_2D_ECC_D3 = new TH2D(dEdx_2D_name_ECC_D3.c_str(),dEdx_2D_name_ECC_D3.c_str(),100, -3.0, 3.0, 400, 0, 30);

  // EndCap A
  string dEdx_2D_name_ECA_D1 = "Clust_on_trk_dEdx_ECA_D1"; 
  TH2D *dEdx_2D_ECA_D1 = new TH2D(dEdx_2D_name_ECA_D1.c_str(),dEdx_2D_name_ECA_D1.c_str(),100, -3.0, 3.0, 400, 0, 30);

  string dEdx_2D_name_ECA_D2 = "Clust_on_trk_dEdx_ECA_D2"; 
  TH2D *dEdx_2D_ECA_D2 = new TH2D(dEdx_2D_name_ECA_D2.c_str(),dEdx_2D_name_ECA_D2.c_str(),100, -3.0, 3.0, 400, 0, 30);

  string dEdx_2D_name_ECA_D3 = "Clust_on_trk_dEdx_ECA_D3"; 
  TH2D *dEdx_2D_ECA_D3 = new TH2D(dEdx_2D_name_ECA_D3.c_str(),dEdx_2D_name_ECA_D3.c_str(),100, -3.0, 3.0, 400, 0, 30);

  
  // Getting the number of entries in the Tree
  Long64_t n_entries = t.fChain->GetEntriesFast();

  // Reading variables from the three
  int                    run_number;
  vector<float>         *v_track_d0;
  vector<float>         *v_track_pt;
  vector<float>         *v_track_eta;
  vector<vector<int>>   *v_clu_on_trk_bec;
  vector<vector<int>>   *v_clu_on_trk_layer;
  vector<vector<float>> *v_clu_on_trk_dEdx;
  vector<vector<float>> *v_clu_on_trk_charge;
  
  // Reading data and filling the Histograms
  for (Long64_t jentry=0; jentry<n_entries;jentry++) {
    t.fChain->GetEntry(jentry);
    Long64_t ientry = t.LoadTree(jentry);
    if (ientry < 0) break;

    run_number              =  t.runNumber; 
    // Reading variables
    v_track_d0              = t.track_d0;
    v_track_pt              = t.track_pt;
    v_track_eta             = t.track_eta;
    v_clu_on_trk_layer      = t.clus_on_trk_layer;
    v_clu_on_trk_dEdx       = t.clus_on_trk_dEdx;
    v_clu_on_trk_bec        = t.clus_on_trk_bec; 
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

	    //Selecting ECC - D1 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD1){
	      // Filling histograms the cluster charge
	      charge_2D_ECC_D1->Fill(track_eta_val,  (*v_clu_on_trk_charge)[t][c]);
	      dEdx_2D_ECC_D1->Fill(track_eta_val,  (*v_clu_on_trk_dEdx)[t][c]);
	    }
	    
	    //Selecting ECC - D2 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD2){
	      // Filling histograms the cluster charge
	      charge_2D_ECC_D2->Fill(track_eta_val,  (*v_clu_on_trk_charge)[t][c]);
	      dEdx_2D_ECC_D2->Fill(track_eta_val,  (*v_clu_on_trk_dEdx)[t][c]);
	    }
	    
	    //Selecting ECC - D3 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECC && (*v_clu_on_trk_layer)[t][c]==detGeo::isD3){
	      // Filling histograms the cluster charge
	      charge_2D_ECC_D3->Fill(track_eta_val,  (*v_clu_on_trk_charge)[t][c]);
	      dEdx_2D_ECC_D3->Fill(track_eta_val,  (*v_clu_on_trk_dEdx)[t][c]);
	    }
	    
	    //Selecting ECA - D1 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD1){
	      // Filling histograms the cluster charge
	      charge_2D_ECA_D1->Fill(track_eta_val,  (*v_clu_on_trk_charge)[t][c]);
	      dEdx_2D_ECA_D1->Fill(track_eta_val,  (*v_clu_on_trk_dEdx)[t][c]);
	    }
	    
	    //Selecting ECA - D2 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD2){
	      // Filling histograms the cluster charge
	      charge_2D_ECA_D2->Fill(track_eta_val,  (*v_clu_on_trk_charge)[t][c]);
	      dEdx_2D_ECA_D2->Fill(track_eta_val,  (*v_clu_on_trk_dEdx)[t][c]);
	    }
	    
	    //Selecting ECA - D3 clusters
	    else if( (*v_clu_on_trk_bec)[t][c]==detGeo::isECA && (*v_clu_on_trk_layer)[t][c]==detGeo::isD3){
	      // Filling histograms the cluster charge
	      charge_2D_ECA_D3->Fill(track_eta_val,  (*v_clu_on_trk_charge)[t][c]);
	      dEdx_2D_ECA_D3->Fill(track_eta_val,  (*v_clu_on_trk_dEdx)[t][c]);
	    }
	    
	  }	    
	}
      }
    }
  }


  
  // Plotting Charge 2D and profiles - Barrel Layers
  TCanvas *c_2D_map_charge_barrel = new TCanvas();
  c_2D_map_charge_barrel->Divide(2,2); 
  c_2D_map_charge_barrel->cd(1);
  charge_2D_IBL->SetStats(0);
  charge_2D_IBL->GetYaxis()->SetTitle("Cluster charge IBL [e]");
  charge_2D_IBL->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_IBL->Draw("colz");
  
  c_2D_map_charge_barrel->cd(2);
  charge_2D_BL->SetStats(0);
  charge_2D_BL->GetYaxis()->SetTitle("Cluster charge B-Layer [e]");
  charge_2D_BL->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_BL->Draw("colz");

  c_2D_map_charge_barrel->cd(3);
  charge_2D_L1->SetStats(0);
  charge_2D_L1->GetYaxis()->SetTitle("Cluster charge Layer-1 [e]");
  charge_2D_L1->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_L1->Draw("colz");

  c_2D_map_charge_barrel->cd(4);
  charge_2D_L2->SetStats(0);
  charge_2D_L2->GetYaxis()->SetTitle("Cluster charge Layer-2 [e]");
  charge_2D_L2->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_L2->Draw("colz");

  //Saving canvas
  string c_2D_map_charge_name = "Run_"+to_string(run_number)+"_dE_maps_all_Barrel_Layers.png";
  c_2D_map_charge_barrel->SaveAs(c_2D_map_charge_name.c_str());

  // Plotting Charge 2D and profiles ECC Disks
  TCanvas *c_2D_map_charge_ECC = new TCanvas();
  c_2D_map_charge_ECC->Divide(2,2); 
  c_2D_map_charge_ECC->cd(1);
  charge_2D_ECC_D1->GetYaxis()->SetTitle("Cluster charge ECC D1 [e]");
  charge_2D_ECC_D1->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_ECC_D1->Draw("colz");
  
  c_2D_map_charge_ECC->cd(2);
  charge_2D_ECC_D2->GetYaxis()->SetTitle("Cluster charge ECC D2 [e]");
  charge_2D_ECC_D2->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_ECC_D2->Draw("colz");

  c_2D_map_charge_ECC->cd(3);
  charge_2D_ECC_D3->GetYaxis()->SetTitle("Cluster charge ECC D3 [e]");
  charge_2D_ECC_D3->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_ECC_D3->Draw("colz");

  //Saving canvas
  string c_2D_map_charge_ECC_name = "Run_"+to_string(run_number)+"_dE_maps_all_ECC_Layers.png";
  c_2D_map_charge_ECC->SaveAs(c_2D_map_charge_ECC_name.c_str());

  // Plotting Charge 2D and profiles ECA Disks
  TCanvas *c_2D_map_charge_ECA = new TCanvas();
  c_2D_map_charge_ECA->Divide(2,2); 
  c_2D_map_charge_ECA->cd(1);
  charge_2D_ECA_D1->GetYaxis()->SetTitle("Cluster charge ECA D1 [e]");
  charge_2D_ECA_D1->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_ECA_D1->Draw("colz");
  
  c_2D_map_charge_ECA->cd(2);
  charge_2D_ECA_D2->GetYaxis()->SetTitle("Cluster charge ECA D2 [e]");
  charge_2D_ECA_D2->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_ECA_D2->Draw("colz");

  c_2D_map_charge_ECA->cd(3);
  charge_2D_ECA_D3->GetYaxis()->SetTitle("Cluster charge ECA D3 [e]");
  charge_2D_ECA_D3->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  charge_2D_ECA_D3->Draw("colz");

  //Saving canvas
  string c_2D_map_charge_ECA_name = "Run_"+to_string(run_number)+"_dE_maps_all_ECA_Layers.png";
  c_2D_map_charge_ECA->SaveAs(c_2D_map_charge_ECA_name.c_str());
    
  //Atlas Style for the plots
  AtlasStyle(); 
  
  // Creazione dei profili
  TProfile *charge_profile_IBL = charge_2D_IBL->ProfileX("charge_profile_IBL");
  TProfile *charge_profile_BL  = charge_2D_BL->ProfileX("charge_profile_BL");
  TProfile *charge_profile_L1  = charge_2D_L1->ProfileX("charge_profile_L1");
  TProfile *charge_profile_L2  = charge_2D_L2->ProfileX("charge_profile_L2");
  TProfile *charge_profile_ECC_D1  = charge_2D_ECC_D1->ProfileX("charge_profile_ECC_D1");
  TProfile *charge_profile_ECC_D2  = charge_2D_ECC_D2->ProfileX("charge_profile_ECC_D2");
  TProfile *charge_profile_ECC_D3  = charge_2D_ECC_D3->ProfileX("charge_profile_ECC_D3");
  TProfile *charge_profile_ECA_D1  = charge_2D_ECA_D1->ProfileX("charge_profile_ECA_D1");
  TProfile *charge_profile_ECA_D2  = charge_2D_ECA_D2->ProfileX("charge_profile_ECA_D2");
  TProfile *charge_profile_ECA_D3  = charge_2D_ECA_D3->ProfileX("charge_profile_ECA_D3");
  
  // Assegnazione colori
  charge_profile_IBL->SetLineColor(kSpring-7);
  charge_profile_IBL->SetMarkerColor(kSpring-7);
  charge_profile_BL->SetLineColor(kAzure+1);
  charge_profile_BL->SetMarkerColor(kAzure+1);
  charge_profile_L1->SetLineColor(kAzure+2);
  charge_profile_L1->SetMarkerColor(kAzure+2);
  charge_profile_L2->SetLineColor(kAzure+3);
  charge_profile_L2->SetMarkerColor(kAzure+3);

  charge_profile_ECC_D1->SetLineColor(kOrange+4);
  charge_profile_ECC_D1->SetMarkerColor(kOrange+4);
  charge_profile_ECC_D1->SetMarkerStyle(22);
  charge_profile_ECC_D2->SetLineColor(kOrange+2);
  charge_profile_ECC_D2->SetMarkerColor(kOrange+2);
  charge_profile_ECC_D2->SetMarkerStyle(22);
  charge_profile_ECC_D3->SetLineColor(kOrange+1);
  charge_profile_ECC_D3->SetMarkerColor(kOrange+1);
  charge_profile_ECC_D3->SetMarkerStyle(22);

  charge_profile_ECA_D1->SetLineColor(kOrange+4);
  charge_profile_ECA_D1->SetMarkerColor(kOrange+4);
  charge_profile_ECA_D1->SetMarkerStyle(23);
  charge_profile_ECA_D2->SetLineColor(kOrange+2);
  charge_profile_ECA_D2->SetMarkerColor(kOrange+2);
  charge_profile_ECA_D2->SetMarkerStyle(23);
  charge_profile_ECA_D3->SetLineColor(kOrange+1);
  charge_profile_ECA_D3->SetMarkerColor(kOrange+1);
  charge_profile_ECA_D3->SetMarkerStyle(23);
  
  // Creazione del canvas e disegno dei profili
  TCanvas *c_charge_profiles = new TCanvas("c_charge_profiles", "Charge_Profiles", 800, 600);
  c_charge_profiles->cd();
  c_charge_profiles->SetGridx();
  c_charge_profiles->SetGridy(); 
  
  charge_profile_IBL->SetTitle("Cluster dE Profiles; track_eta; cluster_charge [e]");
  charge_profile_IBL->Draw(); 
  charge_profile_IBL->GetYaxis()->SetRangeUser(0,240e3);
  charge_profile_IBL->GetYaxis()->SetTitleOffset(1.3); 
  
  charge_profile_BL->Draw("SAME"); 
  charge_profile_L1->Draw("SAME");
  charge_profile_L2->Draw("SAME");
  
  // Build legend
  TLegend *legend = new TLegend(0.41, 0.70, 0.55, 0.91); 
  legend->AddEntry(charge_profile_IBL, "IBL", "lp");
  legend->AddEntry(charge_profile_BL, "B-Layer", "lp");
  legend->AddEntry(charge_profile_L1, "Layer 1", "lp");
  legend->AddEntry(charge_profile_L2, "Layer 2", "lp");
  legend->SetShadowColor(0);
  legend->SetLineColor(kWhite); 
  legend->Draw();

  //Saving canvas
  string c_charge_profiles_name = "Run_"+to_string(run_number)+"_dE_profiles.png";
  c_charge_profiles->SaveAs(c_charge_profiles_name.c_str());
  
  // Canvas for EC dE profiles
  TCanvas *c_charge_profiles_EC = new TCanvas("c_charge_profiles_EC", "Charge_Profiles", 800, 600);
  c_charge_profiles_EC->cd();
  c_charge_profiles_EC->SetGridx();
  c_charge_profiles_EC->SetGridy(); 
  
  charge_profile_ECC_D1->SetTitle("Cluster dE Profiles EC; track_eta; cluster_charge [e]");
  charge_profile_ECC_D1->Draw(); 
  charge_profile_ECC_D1->GetYaxis()->SetRangeUser(15e3,32e3);
  charge_profile_ECC_D1->GetYaxis()->SetTitleOffset(1.65); 
  charge_profile_ECC_D1->Draw();
  charge_profile_ECC_D2->Draw("SAME");
  charge_profile_ECC_D3->Draw("SAME");
  charge_profile_ECA_D1->Draw("SAME");
  charge_profile_ECA_D2->Draw("SAME");
  charge_profile_ECA_D3->Draw("SAME");

  // Build legend
  TLegend *legend_EC = new TLegend(0.41, 0.65, 0.55, 0.91); 
  legend_EC->AddEntry(charge_profile_ECA_D1, "ECA-D1", "lp");
  legend_EC->AddEntry(charge_profile_ECA_D2, "ECA-D2", "lp");
  legend_EC->AddEntry(charge_profile_ECA_D3, "ECA-D3", "lp");
  legend_EC->AddEntry(charge_profile_ECC_D1, "ECC-D1", "lp");
  legend_EC->AddEntry(charge_profile_ECC_D3, "ECC-D2", "lp");
  legend_EC->AddEntry(charge_profile_ECC_D3, "ECC-D2", "lp");
  legend_EC->SetShadowColor(0);
  legend_EC->SetLineColor(kWhite); 
  legend_EC->Draw();

  //Saving canvas
  string c_charge_profiles_name_EC = "Run_"+to_string(run_number)+"_dE_profiles_EC.png";
  c_charge_profiles_EC->SaveAs(c_charge_profiles_name_EC.c_str());
  
  /*************************************************************/  
  // Plotting dEdx 2D and profiles
  // Barrel layers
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

  //Saving canvas
  string c_2D_map_dEdx_name = "Run_"+to_string(run_number)+"_dEdx_maps_all_Barrel_Layers.png";
  c_2D_map_dEdx->SaveAs(c_2D_map_dEdx_name.c_str());

  // Plotting DEdx 2D and profiles ECC Disks
  TCanvas *c_2D_map_dEdx_ECC = new TCanvas();
  c_2D_map_dEdx_ECC->Divide(2,2); 
  c_2D_map_dEdx_ECC->cd(1);
  dEdx_2D_ECC_D1->GetYaxis()->SetTitle("Cluster dEdx ECC D1 [e]");
  dEdx_2D_ECC_D1->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_ECC_D1->Draw("colz");
  
  c_2D_map_dEdx_ECC->cd(2);
  dEdx_2D_ECC_D2->GetYaxis()->SetTitle("Cluster dEdx ECC D2 [e]");
  dEdx_2D_ECC_D2->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_ECC_D2->Draw("colz");

  c_2D_map_dEdx_ECC->cd(3);
  dEdx_2D_ECC_D3->GetYaxis()->SetTitle("Cluster dEdx ECC D3 [e]");
  dEdx_2D_ECC_D3->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_ECC_D3->Draw("colz");

  //Saving canvas
  string c_2D_map_dEdx_ECC_name = "Run_"+to_string(run_number)+"_dEdx_maps_all_ECC_Layers.png";
  c_2D_map_dEdx_ECC->SaveAs(c_2D_map_dEdx_ECC_name.c_str());

  // Plotting DEdx 2D and profiles ECA Disks
  TCanvas *c_2D_map_dEdx_ECA = new TCanvas();
  c_2D_map_dEdx_ECA->Divide(2,2); 
  c_2D_map_dEdx_ECA->cd(1);
  dEdx_2D_ECA_D1->GetYaxis()->SetTitle("Cluster dEdx ECA D1 [e]");
  dEdx_2D_ECA_D1->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_ECA_D1->Draw("colz");
  
  c_2D_map_dEdx_ECA->cd(2);
  dEdx_2D_ECA_D2->GetYaxis()->SetTitle("Cluster dEdx ECA D2 [e]");
  dEdx_2D_ECA_D2->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_ECA_D2->Draw("colz");

  c_2D_map_dEdx_ECA->cd(3);
  dEdx_2D_ECA_D3->GetYaxis()->SetTitle("Cluster dEdx ECA D3 [e]");
  dEdx_2D_ECA_D3->GetXaxis()->SetTitle("Track #eta");
  gPad->SetLogz(); 
  dEdx_2D_ECA_D3->Draw("colz");

  //Saving canvas
  string c_2D_map_dEdx_ECA_name = "Run_"+to_string(run_number)+"_dEdx_maps_all_ECA_Layers.png";
  c_2D_map_dEdx_ECA->SaveAs(c_2D_map_dEdx_ECA_name.c_str());
  
  // Creazione dei profili
  TProfile *dEdx_profile_IBL = dEdx_2D_IBL->ProfileX("dEdx_profile_IBL");
  TProfile *dEdx_profile_BL  = dEdx_2D_BL->ProfileX("dEdx_profile_BL");
  TProfile *dEdx_profile_L1  = dEdx_2D_L1->ProfileX("dEdx_profile_L1");
  TProfile *dEdx_profile_L2  = dEdx_2D_L2->ProfileX("dEdx_profile_L2");
  TProfile *dEdx_profile_ECC_D1  = dEdx_2D_ECC_D1->ProfileX("dEdx_profile_ECC_D1");
  TProfile *dEdx_profile_ECC_D2  = dEdx_2D_ECC_D2->ProfileX("dEdx_profile_ECC_D2");
  TProfile *dEdx_profile_ECC_D3  = dEdx_2D_ECC_D3->ProfileX("dEdx_profile_ECC_D3");
  TProfile *dEdx_profile_ECA_D1  = dEdx_2D_ECA_D1->ProfileX("dEdx_profile_ECA_D1");
  TProfile *dEdx_profile_ECA_D2  = dEdx_2D_ECA_D2->ProfileX("dEdx_profile_ECA_D2");
  TProfile *dEdx_profile_ECA_D3  = dEdx_2D_ECA_D3->ProfileX("dEdx_profile_ECA_D3");
  
  // Assegnazione colori
  dEdx_profile_IBL->SetLineColor(kSpring-7);
  dEdx_profile_IBL->SetMarkerColor(kSpring-7);
  dEdx_profile_BL->SetLineColor(kAzure+1);
  dEdx_profile_BL->SetMarkerColor(kAzure+1);
  dEdx_profile_L1->SetLineColor(kAzure+2);
  dEdx_profile_L1->SetMarkerColor(kAzure+2);
  dEdx_profile_L2->SetLineColor(kAzure+3);
  dEdx_profile_L2->SetMarkerColor(kAzure+3);

  dEdx_profile_ECC_D1->SetLineColor(kOrange+4);
  dEdx_profile_ECC_D1->SetMarkerColor(kOrange+4);
  dEdx_profile_ECC_D1->SetMarkerStyle(22);
  dEdx_profile_ECC_D2->SetLineColor(kOrange+2);
  dEdx_profile_ECC_D2->SetMarkerColor(kOrange+2);
  dEdx_profile_ECC_D2->SetMarkerStyle(22);
  dEdx_profile_ECC_D3->SetLineColor(kOrange+1);
  dEdx_profile_ECC_D3->SetMarkerColor(kOrange+1);
  dEdx_profile_ECC_D3->SetMarkerStyle(22);

  dEdx_profile_ECA_D1->SetLineColor(kOrange+4);
  dEdx_profile_ECA_D1->SetMarkerColor(kOrange+4);
  dEdx_profile_ECA_D1->SetMarkerStyle(23);
  dEdx_profile_ECA_D2->SetLineColor(kOrange+2);
  dEdx_profile_ECA_D2->SetMarkerColor(kOrange+2);
  dEdx_profile_ECA_D2->SetMarkerStyle(23);
  dEdx_profile_ECA_D3->SetLineColor(kOrange+1);
  dEdx_profile_ECA_D3->SetMarkerColor(kOrange+1);
  dEdx_profile_ECA_D3->SetMarkerStyle(23);
  
  // Creazione del canvas e disegno dei profili
  TCanvas *c_dEdx_profiles = new TCanvas("c_dEdx_profiles", "dEdx_Profiles", 800, 600);
  c_dEdx_profiles->cd();
  c_dEdx_profiles->SetGridx();
  c_dEdx_profiles->SetGridy(); 
  
  dEdx_profile_IBL->SetTitle("Cluster dEdx profiles; track_eta; cluster_dEdx [a.u.]");
  dEdx_profile_IBL->GetYaxis()->SetRangeUser(0.8,2);
  dEdx_profile_IBL->GetYaxis()->SetTitleOffset(1.3); 
  dEdx_profile_IBL->Draw(); // Draw profiles
  dEdx_profile_BL->Draw("SAME"); 
  dEdx_profile_L1->Draw("SAME");
  dEdx_profile_L2->Draw("SAME");
  dEdx_profile_ECC_D1->Draw("SAME");
  dEdx_profile_ECC_D2->Draw("SAME");
  dEdx_profile_ECC_D3->Draw("SAME");
  dEdx_profile_ECA_D1->Draw("SAME");
  dEdx_profile_ECA_D2->Draw("SAME");
  dEdx_profile_ECA_D3->Draw("SAME");

   // Build legend
  TLegend *legend_all = new TLegend(0.31, 0.73, 0.65, 0.91);
  legend_all->SetNColumns(3); 
  legend_all->AddEntry(charge_profile_IBL, "IBL", "lp");
  legend_all->AddEntry(charge_profile_ECA_D1, "ECA-D1", "lp");
  legend_all->AddEntry(charge_profile_ECC_D1, "ECC-D1", "lp");
  legend_all->AddEntry(charge_profile_BL, "B-Layer", "lp");
  legend_all->AddEntry(charge_profile_ECA_D2, "ECA-D2", "lp");
  legend_all->AddEntry(charge_profile_ECC_D2, "ECC-D2", "lp");
  legend_all->AddEntry(charge_profile_L1, "Layer 1", "lp");
  legend_all->AddEntry(charge_profile_ECA_D3, "ECA-D3", "lp");
  legend_all->AddEntry(charge_profile_ECC_D3, "ECC-D2", "lp");
  legend_all->AddEntry(charge_profile_L2, "Layer 2", "lp");
  legend_all->SetShadowColor(0);
  legend_all->SetLineColor(kWhite); 
  legend_all->Draw();

  //Saving canvas
  string c_dEdx_profiles_name = "Run_"+to_string(run_number)+"_dEdx_profiles.png";
  c_dEdx_profiles->SaveAs(c_dEdx_profiles_name.c_str());

  /*************************************************************************************/
  
  // Calculate the correction factor for equalize all the layer at t0. All are scaled to layer 2
  // dEdx

  float sf_IBL_dEdx, sf_BL_dEdx, sf_L1_dEdx ;
  int sf_L2_dEdx = 1 ;
  float sf_ECA_D1_dEdx, sf_ECA_D2_dEdx,sf_ECA_D3_dEdx, sf_ECC_D1_dEdx, sf_ECC_D2_dEdx, sf_ECC_D3_dEdx;

  int bin_0_L2_dEdx = dEdx_profile_L2->FindBin(0);
  int bin_0_L1_dEdx = dEdx_profile_L1->FindBin(0);
  int bin_0_BL_dEdx = dEdx_profile_BL->FindBin(0);
  int bin_0_IBL_dEdx = dEdx_profile_IBL->FindBin(0);

  //cout << bin_0_L2_dEdx << " " << bin_0_L1_dEdx << " " << bin_0_BL_dEdx << " " << bin_0_IBL_dEdx << endl; 

  sf_IBL_dEdx = dEdx_profile_L2->GetBinContent(bin_0_L2_dEdx)/dEdx_profile_IBL->GetBinContent(bin_0_IBL_dEdx);
  sf_BL_dEdx = dEdx_profile_L2->GetBinContent(bin_0_L2_dEdx)/dEdx_profile_BL->GetBinContent(bin_0_BL_dEdx);
  sf_L1_dEdx = dEdx_profile_L2->GetBinContent(bin_0_L2_dEdx)/dEdx_profile_L1->GetBinContent(bin_0_L1_dEdx);

  // EC are not corrected so far, SF are set to 1 
  sf_ECA_D1_dEdx = 1;
  sf_ECA_D2_dEdx = 1; 
  sf_ECA_D3_dEdx = 1;
  sf_ECC_D1_dEdx = 1;
  sf_ECC_D2_dEdx = 1;
  sf_ECC_D3_dEdx = 1;

  // Clona i profili originali per mantenere gli originali invariati
  TProfile *scaled_profile_IBL_dEdx = (TProfile*)dEdx_profile_IBL->Clone("Scaled_dEdx_profile_IBL");
  TProfile *scaled_profile_BL_dEdx  = (TProfile*)dEdx_profile_BL->Clone("Scaled_dEdx_profile_BL");
  TProfile *scaled_profile_L1_dEdx  = (TProfile*)dEdx_profile_L1->Clone("Scaled_dEdx_profile_L1");
  TProfile *scaled_profile_L2_dEdx  = (TProfile*)dEdx_profile_L2->Clone("Scaled_dEdx_profile_L2");
  TProfile *scaled_profile_ECA_D1_dEdx  = (TProfile*)dEdx_profile_ECA_D1->Clone("Scaled_dEdx_profile_ECA_D1");
  TProfile *scaled_profile_ECA_D2_dEdx  = (TProfile*)dEdx_profile_ECA_D2->Clone("Scaled_dEdx_profile_ECA_D2");
  TProfile *scaled_profile_ECA_D3_dEdx  = (TProfile*)dEdx_profile_ECA_D3->Clone("Scaled_dEdx_profile_ECA_D3");
  TProfile *scaled_profile_ECC_D1_dEdx  = (TProfile*)dEdx_profile_ECC_D1->Clone("Scaled_dEdx_profile_ECC_D1");
  TProfile *scaled_profile_ECC_D2_dEdx  = (TProfile*)dEdx_profile_ECC_D2->Clone("Scaled_dEdx_profile_ECC_D2");
  TProfile *scaled_profile_ECC_D3_dEdx  = (TProfile*)dEdx_profile_ECC_D3->Clone("Scaled_dEdx_profile_ECC_D3");

  // Scala i profili clonati
  scaled_profile_IBL_dEdx->Scale(sf_IBL_dEdx);
  scaled_profile_BL_dEdx->Scale(sf_BL_dEdx);
  scaled_profile_L1_dEdx->Scale(sf_L1_dEdx);
  scaled_profile_L2_dEdx->Scale(sf_L2_dEdx);
  scaled_profile_ECA_D1_dEdx->Scale(sf_ECA_D1_dEdx);
  scaled_profile_ECA_D2_dEdx->Scale(sf_ECA_D2_dEdx);
  scaled_profile_ECA_D3_dEdx->Scale(sf_ECA_D3_dEdx);
  scaled_profile_ECC_D1_dEdx->Scale(sf_ECC_D1_dEdx);
  scaled_profile_ECC_D2_dEdx->Scale(sf_ECC_D2_dEdx);
  scaled_profile_ECC_D3_dEdx->Scale(sf_ECC_D3_dEdx);

  // Crea un canvas per disegnare i profili scalati
  TCanvas *c_scaled_dEdx = new TCanvas("c_scaled_dEdx", "Scaled dEdx Profiles", 800, 600);
  c_scaled_dEdx->cd();
  c_scaled_dEdx->SetGridx();
  c_scaled_dEdx->SetGridy(); 
 
  // Disegna i profili scalati
  scaled_profile_IBL_dEdx->SetLineColor(kSpring-7);
  scaled_profile_IBL_dEdx->SetLineColor(kSpring-7);
  scaled_profile_BL_dEdx->SetLineColor(kAzure+1);
  scaled_profile_BL_dEdx->SetLineColor(kAzure+1);
  scaled_profile_L1_dEdx->SetLineColor(kAzure+2);
  scaled_profile_L1_dEdx->SetLineColor(kAzure+2);
  scaled_profile_L2_dEdx->SetLineColor(kAzure+3);
  scaled_profile_L2_dEdx->SetLineColor(kAzure+3);

  scaled_profile_ECC_D1_dEdx->SetLineColor(kOrange+4);
  scaled_profile_ECC_D1_dEdx->SetMarkerColor(kOrange+4);
  scaled_profile_ECC_D1_dEdx->SetMarkerStyle(22);
  scaled_profile_ECC_D2_dEdx->SetLineColor(kOrange+2);
  scaled_profile_ECC_D2_dEdx->SetMarkerColor(kOrange+2);
  scaled_profile_ECC_D2_dEdx->SetMarkerStyle(22);
  scaled_profile_ECC_D3_dEdx->SetLineColor(kOrange+1);
  scaled_profile_ECC_D3_dEdx->SetMarkerColor(kOrange+1);
  scaled_profile_ECC_D3_dEdx->SetMarkerStyle(22);

  scaled_profile_ECA_D1_dEdx->SetLineColor(kOrange+4);
  scaled_profile_ECA_D1_dEdx->SetMarkerColor(kOrange+4);
  scaled_profile_ECA_D1_dEdx->SetMarkerStyle(23);
  scaled_profile_ECA_D2_dEdx->SetLineColor(kOrange+2);
  scaled_profile_ECA_D2_dEdx->SetMarkerColor(kOrange+2);
  scaled_profile_ECA_D2_dEdx->SetMarkerStyle(23);
  scaled_profile_ECA_D3_dEdx->SetLineColor(kOrange+1);
  scaled_profile_ECA_D3_dEdx->SetMarkerColor(kOrange+1);
  scaled_profile_ECA_D3_dEdx->SetMarkerStyle(23);

  
  scaled_profile_IBL_dEdx->Draw(); 
  scaled_profile_BL_dEdx->Draw("SAME");
  scaled_profile_L1_dEdx->Draw("SAME");
  scaled_profile_L2_dEdx->Draw("SAME");
  scaled_profile_ECA_D1_dEdx->Draw("SAME");
  scaled_profile_ECA_D2_dEdx->Draw("SAME");
  scaled_profile_ECA_D3_dEdx->Draw("SAME");
  scaled_profile_ECC_D1_dEdx->Draw("SAME");
  scaled_profile_ECC_D2_dEdx->Draw("SAME");
  scaled_profile_ECC_D3_dEdx->Draw("SAME");
  
  legend_all->Draw();

  //Saving canvas
  string c_scaled_dEdx_name = "Run_"+to_string(run_number)+"_dEdx_profiles_corrected.png";
  c_scaled_dEdx->SaveAs(c_scaled_dEdx_name.c_str());

  /**********************************************************************/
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
  
  //cout << sf_IBL_charge << " " << sf_BL_charge << " " << sf_L1_charge << endl; 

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
  c_scaled_charge->SetGridx();
  c_scaled_charge->SetGridy(); 
 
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
  
  //Saving canvas
  string c_scaled_charge_name = "Run_"+to_string(run_number)+"_dE_profiles_corrected.png";
  c_scaled_charge->SaveAs(c_scaled_charge_name.c_str());

  /********************************************************************************************/
  
  // Adding ratio plot in |eta|<2 between barrel layers for dEdx after applying the correction factors
  // Draw profiles and ratio
  TCanvas* c_ratio_dEdx_scaled_barrel = new TCanvas("c_ratio_dEdx_scaled_barrel", "Ratio dEdx scaled - Barrel", 800, 600);
  
  // Upper pad for the profiles
  TPad* upperPad = new TPad("upperPad", "Profiles", 0, 0.4, 1, 1.0);
  upperPad->SetBottomMargin(0.02);
  upperPad->Draw();
  upperPad->SetGridx();
  upperPad->SetGridy();
  upperPad->cd();


  scaled_profile_IBL_dEdx->Draw();
  scaled_profile_IBL_dEdx->GetYaxis()->SetLabelSize(0.055);
  scaled_profile_IBL_dEdx->GetYaxis()->SetTitleSize(0.055);
  scaled_profile_IBL_dEdx->GetXaxis()->SetLabelOffset(2);
  scaled_profile_IBL_dEdx->GetXaxis()->SetLimits(-2.1,2.1);
  scaled_profile_IBL_dEdx->GetYaxis()->SetRangeUser(1.15,1.7);
  scaled_profile_IBL_dEdx->GetYaxis()->SetTitleOffset(1); 
  scaled_profile_BL_dEdx->Draw("SAME");
  scaled_profile_L1_dEdx->Draw("SAME");
  scaled_profile_L2_dEdx->Draw("SAME");
  
  c_ratio_dEdx_scaled_barrel->cd();

  // Calculating the ratio between the dEdx profiles wrt L2
  TGraphErrors* ratio_dEdx_IBL = new TGraphErrors();
  TGraphErrors* ratio_dEdx_BL = new TGraphErrors();
  TGraphErrors* ratio_dEdx_L1 = new TGraphErrors();

  int firstBin = scaled_profile_L2_dEdx->FindBin(-2);
  int lastBin = scaled_profile_L2_dEdx->FindBin(+2);
  
  // IBL 
  for (int i = firstBin; i <= lastBin; i++) {
    double x = scaled_profile_IBL_dEdx->GetBinCenter(i);
    double y1 = scaled_profile_IBL_dEdx->GetBinContent(i);
    double y2 = scaled_profile_L2_dEdx->GetBinContent(i);
    double err1 = scaled_profile_IBL_dEdx->GetBinError(i);
    double err2 = scaled_profile_L2_dEdx->GetBinError(i);

    if (y2 != 0) {
      double ratio = y1/y2;
      double ratioError = ratio * sqrt((err1 / y1) * (err1 / y1) + (err2 / y2) * (err2 / y2));
      ratio_dEdx_IBL->SetPoint(i - 1, x, ratio);
      ratio_dEdx_IBL->SetPointError(i - 1, 0, ratioError);
    }
  }
  
  // B-Layer
  for (int i = firstBin; i <= lastBin; i++) {
    double x = scaled_profile_BL_dEdx->GetBinCenter(i);
    double y1 = scaled_profile_BL_dEdx->GetBinContent(i);
    double y2 = scaled_profile_L2_dEdx->GetBinContent(i);
    double err1 = scaled_profile_BL_dEdx->GetBinError(i);
    double err2 = scaled_profile_L2_dEdx->GetBinError(i);

    if (y2 != 0) {
      double ratio = y1/y2;
      double ratioError = ratio * sqrt((err1 / y1) * (err1 / y1) + (err2 / y2) * (err2 / y2));
      ratio_dEdx_BL->SetPoint(i - 1, x, ratio);
      ratio_dEdx_BL->SetPointError(i - 1, 0, ratioError);
    }
  }
  // Layer-1
  for (int i = firstBin; i <= lastBin; i++) {
    double x = scaled_profile_L1_dEdx->GetBinCenter(i);
    double y1 = scaled_profile_L1_dEdx->GetBinContent(i);
    double y2 = scaled_profile_L2_dEdx->GetBinContent(i);
    double err1 = scaled_profile_L1_dEdx->GetBinError(i);
    double err2 = scaled_profile_L2_dEdx->GetBinError(i);

    if (y2 != 0) {
      double ratio = y1/y2;
      double ratioError = ratio * sqrt((err1 / y1) * (err1 / y1) + (err2 / y2) * (err2 / y2));
      ratio_dEdx_L1->SetPoint(i - 1, x, ratio);
      ratio_dEdx_L1->SetPointError(i - 1, 0, ratioError);
    }
  }

  ratio_dEdx_IBL->SetLineColor(kSpring-7);
  ratio_dEdx_IBL->SetMarkerColor(kSpring-7);
  ratio_dEdx_IBL->SetLineColor(kSpring-7);
  ratio_dEdx_BL->SetLineColor(kAzure+1);
  ratio_dEdx_BL->SetMarkerColor(kAzure+1);
  ratio_dEdx_BL->SetLineColor(kAzure+1);
  ratio_dEdx_L1->SetLineColor(kAzure+2);
  ratio_dEdx_L1->SetMarkerColor(kAzure+2);
  ratio_dEdx_L1->SetLineColor(kAzure+2);

  // Lower pad for the ratio
  TPad* lowerPad = new TPad("lowerPad", "Ratio", 0, 0, 1, 0.4);
  lowerPad->SetTopMargin(0.025);
  lowerPad->SetBottomMargin(0.3);
  lowerPad->Draw();
  lowerPad->SetGridy();
  lowerPad->SetGridx();
  lowerPad->cd();

  ratio_dEdx_IBL->Draw("AP");
  ratio_dEdx_IBL->GetYaxis()->SetNdivisions(505);
  ratio_dEdx_IBL->GetYaxis()->SetRangeUser(0.9,1.1);
  ratio_dEdx_IBL->GetYaxis()->SetLimits(-2.1,2.1);
  ratio_dEdx_IBL->GetYaxis()->SetLabelSize(0.075);
  ratio_dEdx_IBL->GetYaxis()->SetTitleSize(0.075);
  ratio_dEdx_IBL->GetYaxis()->SetTitleOffset(0.7);
  ratio_dEdx_IBL->GetYaxis()->SetTitle("Ratio to L2");
  ratio_dEdx_IBL->GetXaxis()->SetLabelSize(0.075);
  ratio_dEdx_IBL->GetXaxis()->SetTitleSize(0.075);
  ratio_dEdx_IBL->GetXaxis()->SetTitle("Track eta");
  ratio_dEdx_BL->Draw("P");
  ratio_dEdx_L1->Draw("P");

  TGraph *ref_line = new TGraph();
  ref_line->SetPoint(0,-1000,1);
  ref_line->SetPoint(1,1000,1);
  ref_line->SetLineStyle(7);
  ref_line->SetLineWidth(2);
  
  ref_line->Draw("L");

  upperPad->cd(); 
  legend->Draw();

  c_ratio_dEdx_scaled_barrel->cd();

  //Saving canvas
  string c_dEdx_profiles_ratio_name = "Run_"+to_string(run_number)+"_dEdx_profiles_RatioTo_L2.png";
  c_ratio_dEdx_scaled_barrel->SaveAs(c_dEdx_profiles_ratio_name.c_str());

  
  
  /***********************************************************************/

  // Print the scales factors for dEdx
  cout << "Run t0 correction factors IBL - BL - L1. Corrected to L2 dEdx at track_eta = 0" << endl; 
  cout << sf_IBL_dEdx << " " << sf_BL_dEdx << " " << sf_L1_dEdx << endl; 
  
  app.Run(true); 
  
  return 0; 
}
