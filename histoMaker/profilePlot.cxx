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

using namespace std;

int main(){

  // Initialize GUI
  TApplication app(0,NULL, NULL); 
  
  // Declare run numbers you want to plot
  vector<int> v_run_numbers = {302393};

  string path_to_files = "/home/simone/Fisica_PhD/2024/dEdx/DarioNtuple/pixelmoduleeq/histoMaker/";

  // Declare profiles per each run numbers
  vector<TH1*> v_dEdx_profiles ;
  vector<TH1*> v_dEdx_sf_profiles ;
  vector<TH1*> v_dEdx_RMS_sf_profiles ; 
  
  // Loop over run numbers

  for(auto run : v_run_numbers){
    string fileName = path_to_files + "HistoFile_Run_" + to_string(run) + ".root" ;

    TFile *run_file = TFile::Open(fileName.c_str());
    
    gDirectory->cd("/Track_dEdx");
    cout << gDirectory->GetPath() << endl; 
    
    TH2D *m_dEdx = (TH2D*)gDirectory->Get("trk_dEdx");
    TH2D *m_dEdx_SF = (TH2D*)gDirectory->Get("trk_dEdx_withSF");
    TH2D *m_dEdx_RMS_SF = (TH2D*)gDirectory->Get("trk_dEdx_RMS_withSF");

    
    string proj_dEdx_name = "ProjX_dEdx_" + to_string(run);
    string proj_dEdx_SF_name = "ProjX_dEdx_SF" + to_string(run);
    string proj_dEdx_RMS_SF_name = "ProjX_dEdx_RMS_SF" + to_string(run);  
    
    TH1D* Proj_dEdx = m_dEdx->ProfileX(proj_dEdx_name.c_str());
    TH1D* Proj_dEdx_SF = m_dEdx_SF->ProfileX(proj_dEdx_SF_name.c_str());
    TH1D* Proj_dEdx_RMS_SF = m_dEdx_RMS_SF->ProfileX(proj_dEdx_RMS_SF_name.c_str());

    
    v_dEdx_profiles.push_back(Proj_dEdx);
    v_dEdx_sf_profiles.push_back(Proj_dEdx_SF);
    v_dEdx_RMS_sf_profiles.push_back(Proj_dEdx_RMS_SF); 
        
  }

  
  for(int n=0; n < static_cast<int>(v_dEdx_profiles.size()); n++){
    
  }
  

  return 0; 
}
