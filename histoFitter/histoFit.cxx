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
#include <TH2.h>
#include <TPad.h>
#include <TStyle.h>

// Fit library
#include "fitClass.h"
#include "Atlas_style.h"

using namespace std;

namespace fitPar{
  float fitLeftMargin = 1.2;
  float fitRightMargin = 1.5;
  string fitFunType = "gaus";
  // Minimum number of entries in the dEdx TH1 to perform the fit 
  int minN_entries = 200; 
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

int main() {

  //AtlasStyle(); 

  // Run number
  int run_num = 452241;

  // Output file
  ofstream mpv_file_etaPhi_modules;
  string ofile_name = "mpv_file_etaPhi_modules_run_" + to_string(run_num) ; 
  mpv_file_etaPhi_modules.open(ofile_name.c_str());

  // Output file
  ofstream mpv_file_eta_slices;
  string ofile_name_slice = "mpv_file_eta_slices_run_" + to_string(run_num) ; 
  mpv_file_eta_slices.open(ofile_name_slice.c_str()); 
  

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

  // File name
  string fileName = "HistoFile_Run_" + to_string(run_num) + ".root";

  // Open the root file with all the histograms
  TFile *histoFile = new TFile(fileName.c_str(),"UPDATE"); 
  if (!histoFile || histoFile->IsZombie()) {
    cerr << "Error: Cannot open file!" << endl;
    return 1;
  }

  //Directory iniziale
  
  TDirectory *topDir = gDirectory;
  TDirectory *fitDir = nullptr; 
  if (topDir->GetDirectory("Fit_Eta_Phi_Modules")){
    fitDir = topDir->GetDirectory("Fit_Eta_Phi_Modules");
  } else {
    fitDir = topDir->mkdir("Fit_Eta_Phi_Modules");
  }

  // Directory to store the maps 2D of mpv, chi2R and Nentries
  // Name of the directory of the 2D maps
  string map2D_dirName = "Maps_2D_plot_etaModule";
  
  TDirectory *mapDir = nullptr;
  
  if (topDir->GetDirectory(map2D_dirName.c_str())){
    mapDir = topDir->GetDirectory(map2D_dirName.c_str());
  } else {
    mapDir = topDir->mkdir(map2D_dirName.c_str());
  } 
  
  // Reading the histograms in the file per each layer and eta/phi module
  // Loop over detector's layer
  for (const string& layer : v_layer) {

    // Moving to the top directory
    topDir->cd(); 
    
    // Declare TH2 for mpv, chi2, nentries maps
    string mpv_2D_name = "Modules_mpv_map_"+layer; 
    TH2D *mpv_2D = new TH2D(mpv_2D_name.c_str(),mpv_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, static_cast<int>(m_phiM[layer]->size()), (*m_phiM[layer])[0]-0.5, (*m_phiM[layer])[m_phiM[layer]->size()-1]+0.5);

    string chi2R_2D_name = "Modules_chi2R_map_"+layer; 
    TH2D *chi2R_2D = new TH2D(chi2R_2D_name.c_str(),chi2R_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, static_cast<int>(m_phiM[layer]->size()), (*m_phiM[layer])[0]-0.5, (*m_phiM[layer])[m_phiM[layer]->size()-1]+0.5);

    string Nentries_2D_name = "Modules_Nentries_map_"+layer; 
    TH2D *Nentries_2D = new TH2D(Nentries_2D_name.c_str(),Nentries_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, static_cast<int>(m_phiM[layer]->size()), (*m_phiM[layer])[0]-0.5, (*m_phiM[layer])[m_phiM[layer]->size()-1]+0.5);

    // Creating Directory to store the fit results
    fitDir->cd();
    TDirectory *layerDir;
    if (fitDir->GetDirectory(layer.c_str())){
      layerDir = fitDir->GetDirectory(layer.c_str());
    } else {
       layerDir = fitDir->mkdir(layer.c_str());
    }

    // Loop over eta modules
    for (const int& etaM : *m_etaM[layer]){
      // Creating Dir to store the fit results
      layerDir->cd();
      TDirectory *etaMDir;
      string etaMDir_name = "etaM_"+to_string(etaM);
      
      if (layerDir->GetDirectory(etaMDir_name.c_str())){
	etaMDir = layerDir->GetDirectory(etaMDir_name.c_str());
      } else {
	etaMDir = layerDir->mkdir(etaMDir_name.c_str());
      }

      // Going back to the top Dir to read the Histograms of the dEdx
      topDir->cd();
      
      // Name of the directory of the plot
      string EtaMdirName = "Eta_Phi_Modules;1/"+layer+"/etaM_"+to_string(etaM)+"/";
      // Check that the directory exist
      TDirectory *modDir = (TDirectory*)histoFile->Get(EtaMdirName.c_str());
      if (!modDir) {
	std::cerr << "Errore: Directory non trovata!" << std::endl;
	histoFile->Close();
	return 1;
      }
      // Moving to the directory of the corresponding etaM in each layer 
      histoFile->cd(EtaMdirName.c_str());

      // Get the current directory
      TDirectory *dir = gDirectory;
      // Get the list of all keys (objects) in the directory
      TIter next(dir->GetListOfKeys());
      TKey *key;

      etaMDir->cd();
	  
      // Loop over phi modules
      for (const int& phiM : *m_phiM[layer]){
	// Histo name
       	string histoName = layer+"_dEdx_etaM_"+to_string(etaM)+"_phiM_"+to_string(phiM);

	key = (TKey*)next();
	
	// Get the class name of the object
	TClass *cl = gROOT->GetClass(key->GetClassName());

	
	// Check if the object is a histogram (TH1 derived class)
	if (cl->InheritsFrom("TH1")) {
	  // Cast the object to TH1F or TH1, etc.
	  TH1F *h_dEdx = (TH1F*)key->ReadObj();
	
	  //Define the fit function name
	  string fitFunName = "fun_"+layer+"_dEdx_etaM_"+to_string(etaM)+"_phiM_"+to_string(phiM);
	  // Fitting the histogram
	  double mpv;
	  double chi2R;
	  int dEdx_N_entries = h_dEdx->GetEntries();

	  // Fitting function
	  TF1 *fitFun = new TF1(fitFunName.c_str(),fitPar::fitFunType.c_str());
	  
	  histoFit(h_dEdx, fitFun, fitPar::fitLeftMargin, fitPar::fitRightMargin, mpv, fitPar::minN_entries, chi2R);
	
	  // Saving mpv in the output file
	  mpv_file_etaPhi_modules << m_bec[layer] << " " << m_layerID[layer] << " "
				  << etaM << " " << phiM << " " << dEdx_N_entries << " "
				  << chi2R << " " << mpv << endl; 	
	  
	  // print an error if ndf = 0
	  if(to_string(chi2R)=="inf") cout << "Error fit ndf=0 " << layer << " etaM " << etaM << " phiM " << phiM << endl;
	  
	  if(etaMDir->Get(h_dEdx->GetName())){
	    cout << "File " << h_dEdx->GetName() << " already exist, not saving it" << endl; 
	  } else {
	    cout << "File " << h_dEdx->GetName() << " saved to " << fileName << endl;
	    h_dEdx->Write();
	  }

	  // Filling 2D maps with mpv, chi2R and entries
	  int binX = mpv_2D->GetXaxis()->FindBin(etaM);
	  int binY = mpv_2D->GetYaxis()->FindBin(phiM);
	  int bin_n = mpv_2D->GetBin(binX, binY,0);
	  mpv_2D->SetBinContent(bin_n, mpv);
	  chi2R_2D->SetBinContent(bin_n, chi2R);
	  Nentries_2D->SetBinContent(bin_n, dEdx_N_entries); 
	  
	}
      }
    }

    // Saving 2D maps of mpv, chi2R, entries in the root file
    // Going back to the top Dir
    topDir->cd();
    mapDir->cd();
    
    // Setting proper axis label
    mpv_2D->GetXaxis()->SetTitle("#eta Module");
    mpv_2D->SetMinimum(0); 
    mpv_2D->GetYaxis()->SetTitle("#phi Module");

    chi2R_2D->GetXaxis()->SetTitle("#eta Module");
    chi2R_2D->SetMinimum(0); 
    chi2R_2D->GetYaxis()->SetTitle("#phi Module");

    Nentries_2D->GetXaxis()->SetTitle("#eta Module");
    Nentries_2D->GetYaxis()->SetTitle("#phi Module");
    
    // Saving maps 2D
    // mpv
    if(mapDir->Get(mpv_2D->GetName())){
      cout << "File " << mpv_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << mpv_2D->GetName() << " saved to " << fileName << endl;
      mpv_2D->Write();
    }
    // chi2R
    if(mapDir->Get(chi2R_2D->GetName())){
      cout << "File " << chi2R_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << chi2R_2D->GetName() << " saved to " << fileName << endl;
      chi2R_2D->Write();
    }
    // N_entries
    if(mapDir->Get(Nentries_2D->GetName())){
      cout << "File " << Nentries_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << Nentries_2D->GetName() << " saved to " << fileName << endl;
      Nentries_2D->Write();
    }
  }

  mpv_file_etaPhi_modules.close(); 
  
  
  /**********************************************************************/
  // Reading the histograms in the file per each layer and eta module slices
  
  //Directory iniziale
  
  topDir->cd();
  TDirectory *fitDir_slice = nullptr; 
  if (topDir->GetDirectory("Fit_Eta_Modules_Slice")){
    fitDir_slice = topDir->GetDirectory("Fit_Eta_Modules_Slice");
  } else {
    fitDir_slice = topDir->mkdir("Fit_Eta_Modules_Slice");
  }

  // Name of the directory of the 2D maps
  string mapSlice2D_dirName = "Maps_2D_plot_etaSlices";
  
  TDirectory *mapSliceDir = nullptr;
  
  if (topDir->GetDirectory(mapSlice2D_dirName.c_str())){
    mapSliceDir = topDir->GetDirectory(mapSlice2D_dirName.c_str());
  } else {
    mapSliceDir = topDir->mkdir(mapSlice2D_dirName.c_str());
  } 

  // Declare TH2 for mpv, chi2, nentries maps for the pixel barrel
  string mpv_2D_barrel_name = "Slice_mpv_map_Barrel"; 
  TH2D *mpv_2D_barrel = new TH2D(mpv_2D_barrel_name.c_str(),mpv_2D_barrel_name.c_str(), static_cast<int>(m_etaM["IBL"]->size()), (*m_etaM["IBL"])[0]-0.5, (*m_etaM["IBL"])[m_etaM["IBL"]->size()-1]+0.5, 4, -0.5, +3.5);
  
  // Reading the histograms in the file per each layer and eta/phi module
  // Loop over detector's layer
  for (const string& layer : v_layer) {
    
    // Declare TH2 for mpv, chi2, nentries maps
    string mpv_2D_name = "Slice_mpv_map_"+layer; 
    TH2D *mpv_2D = new TH2D(mpv_2D_name.c_str(),mpv_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, 1, -0.5, +0.5);

    string chi2R_2D_name = "Slice_chi2R_map_"+layer; 
    TH2D *chi2R_2D = new TH2D(chi2R_2D_name.c_str(),chi2R_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, 1, -0.5, +0.5);

    string Nentries_2D_name = "Slice_Nentries_map_"+layer; 
    TH2D *Nentries_2D = new TH2D(Nentries_2D_name.c_str(),Nentries_2D_name.c_str(), static_cast<int>(m_etaM[layer]->size()), (*m_etaM[layer])[0]-0.5, (*m_etaM[layer])[m_etaM[layer]->size()-1]+0.5, 1, -0.5, +0.5); 
    
    
    // Creating Directory to store the fit results
    fitDir_slice->cd();
    TDirectory *layerDir;
    if (fitDir_slice->GetDirectory(layer.c_str())){
      layerDir = fitDir_slice->GetDirectory(layer.c_str());
    } else {
       layerDir = fitDir_slice->mkdir(layer.c_str());
    }
    
    // Name of the directory of the plot
    string EtaMdirName = "Eta_Modules_Slice;1/"+layer;
    // Check that the directory exist
    TDirectory *modDir = (TDirectory*)histoFile->Get(EtaMdirName.c_str());
    if (!modDir) {
      std::cerr << "Errore: Directory non trovata!" << std::endl;
      histoFile->Close();
      return 1;
    }
    // Moving to the directory of the corresponding etaM in each layer 
    histoFile->cd(EtaMdirName.c_str());

    // Get the current directory
    TDirectory *dir = gDirectory;
    // Get the list of all keys (objects) in the directory
    TIter next(dir->GetListOfKeys());
    TKey *key;
    
    // Loop over the plots
    for (const int& etaM : *m_etaM[layer]){

      // Declaring phiM variable = 0 even if we do not have phiM variable in the EtaSlice
      int phiM = 0; 

      key = (TKey*)next();	
      
      // Get the class name of the object
      TClass *cl = gROOT->GetClass(key->GetClassName());
      
      // Check if the object is a histogram (TH1 derived class)
      if (cl->InheritsFrom("TH1")) {
	// Cast the object to TH1F or TH1, etc.
	TH1F *h_dEdx = (TH1F*)key->ReadObj();

	//Define the fit function name
	string fitFunName = "fun_"+layer+"_dEdx";
	// Fitting the histogram
	double mpv;
	double chi2R;
	int dEdx_N_entries = h_dEdx->GetEntries();

	TF1 *fitFun = new TF1(fitFunName.c_str(),fitPar::fitFunType.c_str());

	histoFit(h_dEdx, fitFun, fitPar::fitLeftMargin, fitPar::fitRightMargin, mpv, fitPar::minN_entries, chi2R);

	// Saving mpv in the output file
	mpv_file_eta_slices << m_bec[layer] << " " << m_layerID[layer] << " "
				<< etaM << " " << dEdx_N_entries << " "
				<< chi2R << " " << mpv << endl;

	if(to_string(chi2R)=="inf") cout << "Error fit ndf=0 " << layer << " etaM " << etaM << endl;  
	
	layerDir->cd();
	if(layerDir->Get(h_dEdx->GetName())){
	  cout << "File " << h_dEdx->GetName() << " already exist, not saving it" << endl; 
	} else {
	  cout << "File " << h_dEdx->GetName() << " saved to " << fileName << endl; 
	  h_dEdx->Write();

	  // Filling 2D maps with mpv, chi2R and entries
	  int binX = mpv_2D->GetXaxis()->FindBin(etaM);
	  int binY = mpv_2D->GetYaxis()->FindBin(phiM);
	  int bin_n = mpv_2D->GetBin(binX, binY,0);
	  mpv_2D->SetBinContent(bin_n, mpv);
	  chi2R_2D->SetBinContent(bin_n, chi2R);
	  Nentries_2D->SetBinContent(bin_n, dEdx_N_entries);

	  if(m_bec[layer] == detGeo::isBarrel){
	    // Setting up summary map of mpv per pixel barrel layers
	    binX = mpv_2D_barrel->GetXaxis()->FindBin(etaM);
	    binY = mpv_2D_barrel->GetYaxis()->FindBin(m_layerID[layer]);
	    bin_n = mpv_2D_barrel->GetBin(binX, binY,0);
	    mpv_2D_barrel->SetBinContent(bin_n, mpv);
	  }
	  
	}
      }
    }

    // Saving 2D maps of mpv, chi2R, entries in the root file
    // Going back to the top Dir
    topDir->cd();
    mapSliceDir->cd();
    
    // Setting proper axis label
    mpv_2D->GetXaxis()->SetTitle("#eta Module");
    mpv_2D->SetMinimum(0); 

    mpv_2D_barrel->GetXaxis()->SetTitle("#eta Module");
    mpv_2D_barrel->SetMinimum(0); 
    mpv_2D_barrel->GetYaxis()->SetTitle("#Layer ID");

    chi2R_2D->GetXaxis()->SetTitle("#eta Module");
    chi2R_2D->SetMinimum(0); 

    Nentries_2D->GetXaxis()->SetTitle("#eta Module");
    
    // Saving maps 2D
    // mpv
    if(mapDir->Get(mpv_2D->GetName())){
      cout << "File " << mpv_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << mpv_2D->GetName() << " saved to " << fileName << endl;
      mpv_2D->Write();
    }
    // chi2R
    if(mapDir->Get(chi2R_2D->GetName())){
      cout << "File " << chi2R_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << chi2R_2D->GetName() << " saved to " << fileName << endl;
      chi2R_2D->Write();
    }
    // N_entries
    if(mapDir->Get(Nentries_2D->GetName())){
      cout << "File " << Nentries_2D->GetName() << " already exist, not saving it" << endl; 
    } else {
      cout << "File " << Nentries_2D->GetName() << " saved to " << fileName << endl;
      Nentries_2D->Write();
    }
  }

  
  //Saving File & Changing labels

  char const *range[4] = {"IBL", "BL", "L1", "L2"};
  for (int i=1;i<=4;i++) mpv_2D_barrel->GetYaxis()->SetBinLabel(i,range[i-1]);
  gStyle->SetPaintTextFormat("4.2f");

  mpv_2D_barrel->Draw("colz" "text");

  app.Run(true); 
  
  if(mapDir->Get(mpv_2D_barrel->GetName())){
    cout << "File " << mpv_2D_barrel->GetName() << " already exist, not saving it" << endl; 
  } else {
    cout << "File " << mpv_2D_barrel->GetName() << " saved to " << fileName << endl;
    mpv_2D_barrel->Write();
  }
  
  mpv_file_eta_slices.close();
  
  return 0; 
}
