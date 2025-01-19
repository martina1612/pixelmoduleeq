#include <iostream>
#include <fstream>

#include "TFile.h"
#include "TH1.h"
#include "TH2.h"
#include "TProfile.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TPad.h"
#include "TAxis.h"
#include "TDirectory.h"
#include "TApplication.h"

#include "Atlas_style.h"

using namespace std;

int main(){

  // Initialize GUI
  TApplication app(0,NULL, NULL);

  AtlasStyle(); 
  
  // Declare run numbers you want to plot
  vector<int> v_run_numbers = {302137, 311402, 326551, 337052};

  string path_to_files = "~/Fisica_PhD/2024/dEdx/DarioNtuple/data_Track_dEdx/";

  // Declare profiles per each run numbers
  vector<TH1*> v_dEdx_profiles ;
  vector<TH1*> v_dEdx_sf_profiles ;
  vector<TH1*> v_dEdx_new_profiles ;
  vector<TH1*> v_dEdx_RMS_sf_profiles ;
  vector<TH1*> v_dEdx_RMS_new_profiles ; 
  
  // Loop over run numbers

  for(auto run : v_run_numbers){
    string fileName = path_to_files + "HistoFile_Run_" + to_string(run) + ".root" ;

    TFile *run_file = TFile::Open(fileName.c_str());
    
    gDirectory->cd("/Track_dEdx");
    
    TH2D *m_dEdx = (TH2D*)gDirectory->Get("trk_dEdx");
    TH2D *m_dEdx_SF = (TH2D*)gDirectory->Get("trk_dEdx_withSF");
    TH2D *m_dEdx_RMS_SF = (TH2D*)gDirectory->Get("trk_dEdx_RMS_withSF");
    TH2D *m_dEdx_new = (TH2D*)gDirectory->Get("trk_dEdx_new");
    TH2D *m_dEdx_RMS_new = (TH2D*)gDirectory->Get("trk_dEdx_RMS_new");

    
    string proj_dEdx_name = "ProjX_dEdx_" + to_string(run);
    string proj_dEdx_SF_name = "ProjX_dEdx_SF" + to_string(run);
    string proj_dEdx_RMS_SF_name = "ProjX_dEdx_RMS_SF" + to_string(run);  
    string proj_dEdx_new_name = "ProjX_dEdx_new" + to_string(run);
    string proj_dEdx_RMS_new_name = "ProjX_dEdx_RMS_new" + to_string(run);  
    
    TH1D* Proj_dEdx = m_dEdx->ProfileX(proj_dEdx_name.c_str());
    TH1D* Proj_dEdx_SF = m_dEdx_SF->ProfileX(proj_dEdx_SF_name.c_str());
    TH1D* Proj_dEdx_RMS_SF = m_dEdx_RMS_SF->ProfileX(proj_dEdx_RMS_SF_name.c_str());
    TH1D* Proj_dEdx_new = m_dEdx_new->ProfileX(proj_dEdx_new_name.c_str());
    TH1D* Proj_dEdx_RMS_new = m_dEdx_RMS_new->ProfileX(proj_dEdx_RMS_new_name.c_str());

    
    v_dEdx_profiles.push_back(Proj_dEdx);
    v_dEdx_sf_profiles.push_back(Proj_dEdx_SF);
    v_dEdx_RMS_sf_profiles.push_back(Proj_dEdx_RMS_SF); 
    v_dEdx_new_profiles.push_back(Proj_dEdx_new);
    v_dEdx_RMS_new_profiles.push_back(Proj_dEdx_RMS_new); 

  }

  // Print dEdx with SF

  vector<int> Colors = {41, 46, 30, 38};

  TCanvas *c_dEdx_sf = new TCanvas();
  c_dEdx_sf->cd(); 

  for(int n=0; n < static_cast<int>(v_dEdx_sf_profiles.size()); n++){
  
    if(n==0) {
      v_dEdx_sf_profiles[n]->Draw();
      v_dEdx_sf_profiles[n]->GetYaxis()->SetTitle("track dEdx [a.u]");
      v_dEdx_sf_profiles[n]->GetYaxis()->SetRangeUser(0.75, 1.35);    
    }
    else {
        v_dEdx_sf_profiles[n]->SetMarkerColor(Colors[n]);
	v_dEdx_sf_profiles[n]->SetLineColor(Colors[n]);
    	v_dEdx_sf_profiles[n]->Draw("same");
    }
  }

  TLegend *legend = new TLegend(0.3, 0.6, 0.5, 0.9);
  legend->SetShadowColor(0);
  legend->AddEntry(v_dEdx_sf_profiles[0], to_string(v_run_numbers[0]).c_str(), "pl");
  legend->AddEntry(v_dEdx_sf_profiles[1], to_string(v_run_numbers[1]).c_str(), "pl");
  legend->AddEntry(v_dEdx_sf_profiles[2], to_string(v_run_numbers[2]).c_str(), "pl"); 
  legend->AddEntry(v_dEdx_sf_profiles[3], to_string(v_run_numbers[3]).c_str(), "pl"); 
  
  legend->Draw();

  // Old dEdx vs new dEdx

  TCanvas *c_dEdx_old_new = new TCanvas();
  c_dEdx_old_new->cd();

  v_dEdx_new_profiles[0]->SetMarkerColor(Colors[0]);
  v_dEdx_new_profiles[0]->SetLineColor(Colors[0]);
  v_dEdx_profiles[0]->SetMarkerColor(Colors[1]);
  v_dEdx_profiles[0]->SetLineColor(Colors[1]);
  v_dEdx_new_profiles[0]->GetYaxis()->SetTitle("track dEdx [a.u]");
  v_dEdx_new_profiles[0]->GetYaxis()->SetRangeUser(0.75, 1.35);    
  

  v_dEdx_new_profiles[0]->Draw();
  v_dEdx_profiles[0]->Draw("same"); 

  TLegend *legend_1 = new TLegend(0.3, 0.6, 0.5, 0.9);
  legend_1->SetShadowColor(0);
  legend_1->AddEntry(v_dEdx_new_profiles[0], (to_string(v_run_numbers[0])+"new").c_str(), "pl");
  legend_1->AddEntry(v_dEdx_profiles[0], (to_string(v_run_numbers[0])+"old").c_str(), "pl");

  legend_1->Draw();

  // new dEdx vs SFs

  TCanvas *c_dEdx_new_sf = new TCanvas();
  c_dEdx_new_sf->cd();

  v_dEdx_new_profiles[0]->SetMarkerColor(Colors[0]);
  v_dEdx_new_profiles[0]->SetLineColor(Colors[0]);
  //v_dEdx_sf_profiles[0]->SetMarkerColor(Colors[1]);
  //v_dEdx_sf_profiles[0]->SetLineColor(Colors[1]);
  v_dEdx_new_profiles[0]->GetYaxis()->SetTitle("track dEdx [a.u]");
  v_dEdx_new_profiles[0]->GetYaxis()->SetRangeUser(0.75, 1.35);    
  

  v_dEdx_new_profiles[0]->Draw();
  v_dEdx_sf_profiles[0]->Draw("same"); 

  TLegend *legend_2 = new TLegend(0.3, 0.6, 0.5, 0.9);
  legend_2->SetShadowColor(0);
  legend_2->AddEntry(v_dEdx_new_profiles[0], (to_string(v_run_numbers[0])+" new").c_str(), "pl");
  legend_2->AddEntry(v_dEdx_sf_profiles[0], (to_string(v_run_numbers[0])+" with SFs").c_str(), "pl");

  legend_2->Draw();


  // RMS with SF 

  TCanvas *c_dEdx_RMS_sf = new TCanvas();
  c_dEdx_RMS_sf->cd(); 

  for(int n=0; n < static_cast<int>(v_dEdx_RMS_sf_profiles.size()); n++){
    
    if(n==0) {
      v_dEdx_RMS_sf_profiles[n]->Draw();
      v_dEdx_RMS_sf_profiles[n]->GetYaxis()->SetTitle("track dEdx_RMS [a.u]");
      v_dEdx_RMS_sf_profiles[n]->GetYaxis()->SetRangeUser(-0.1, 0.6);    
    }
    else {
      v_dEdx_RMS_sf_profiles[n]->SetMarkerColor(Colors[n]);
      v_dEdx_RMS_sf_profiles[n]->SetLineColor(Colors[n]);
      v_dEdx_RMS_sf_profiles[n]->Draw("same");
    }
  }
   
  legend->Draw();

  // new dEdx RMS vs SFs

  TCanvas *c_dEdx_RMS_new_sf = new TCanvas();
  c_dEdx_RMS_new_sf->cd();

  v_dEdx_RMS_new_profiles[0]->SetMarkerColor(Colors[0]);
  v_dEdx_RMS_new_profiles[0]->SetLineColor(Colors[0]);
  //v_dEdx_sf_profiles[0]->SetMarkerColor(Colors[1]);
  //v_dEdx_sf_profiles[0]->SetLineColor(Colors[1]);
  v_dEdx_RMS_new_profiles[0]->GetYaxis()->SetTitle("track dEdx_RMS [a.u]");
  v_dEdx_RMS_new_profiles[0]->GetYaxis()->SetRangeUser(-0.10, 0.6);    
  

  v_dEdx_RMS_new_profiles[0]->Draw();
  v_dEdx_RMS_sf_profiles[0]->Draw("same"); 

  legend_2->Draw();

  
  app.Run(true); 
  
  return 0; 
}
