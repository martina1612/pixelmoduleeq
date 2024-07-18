
#include "TFile.h"
#include "TH1F.h"
#include "TTreeReader.h"
#include "TTreeReaderValue.h"
#include "TString.h"
#include "TTree.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;



   int count_noRebin = 0;
   int count_rebin = 0;
   int count_rebinIBL = 0;
   int count_rebinL0 = 0;
   int count_rebinL1 = 0;
   int count_rebinL2 = 0;
   int count_endcap = 0;
   TH1I* histCount_rebin = new TH1I("count_rebin", "count_rebin", 50000, 0, 50000);
   TH1I* histCount_noRebin = new TH1I("count_noRebin", "count_noRebin", 50000, 0, 50000);

std::vector<std::string> names;

   std::map<std::tuple<int,int,int,int>,TH1F*> dEdxModule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
   std::map<std::tuple<int,int,int,int>,float> MPVModule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
   std::map<std::tuple<int,int,int,int>,float> MPVerrModule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
   std::map<std::tuple<int,int,int,int>,float> entriesModule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
   std::map<std::tuple<int,int,int,int>,float> redChiSquareModule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]

   std::map<std::tuple<int,int,int,int>,TH1F*> dEdxModule_rebin; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
   std::map<std::tuple<int,int,int,int>,float> MPVModule_rebin; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
   std::map<std::tuple<int,int,int,int>,float> MPVerrModule_rebin; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
   std::map<std::tuple<int,int,int,int>,float> entriesModule_rebin; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
   std::map<std::tuple<int,int,int,int>,float> redChiSquareModule_rebin; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]

std::map<std::tuple<int,int>,int> minPhi; //minPhi[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,int> maxPhi; //maxPhi[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,int> minEta; //minEta[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int>,int> maxEta; //maxEta[IsEndcap][hitLayer][phi]

std::map<std::tuple<int,int,int>,float> phiToAngle; //phiToAngle[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int>,std::vector<int>> phiVector; //phiVector[IsEndcap][hitLayer]

   std::map<std::tuple<int,int>,TH2F*> MPV; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> MPVerr; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> entries; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> redChiSquare; //MPV[IsEndcap][hitLayer]

   std::map<std::tuple<int,int>,TH2F*> MPV_rebin; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> MPVerr_rebin; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> entries_rebin; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> redChiSquare_rebin; //MPV[IsEndcap][hitLayer]

TString inputfile;

template <typename Range, typename T>
bool contains(Range range, T element) {
    return std::find(std::begin(range), std::end(range), element) != std::end(range);
}

template <typename T>
bool contains(std::initializer_list<T> range, T element) {
    return contains<std::vector<int>>(range, element);
}

void formTitle(TString& plotName, int isEC, int layer) {
  TString barOrEnd = "Barrel";
  if (isEC!=0) {
    barOrEnd.Form("EC%i", isEC);
  }
  TString layerCorr;
  layerCorr.Form("L%i", layer);
  if (isEC==0) {
    if (layer==0) layerCorr = "IBL";
    else layerCorr.Form("L%i", layer-1);
  }
  plotName.Form("%s_%s", barOrEnd.Data(), layerCorr.Data());
  plotName.ReplaceAll("-","m");
}

void loadMap(TString type){
  
  //read hists name from file
  TFile *f = new TFile(inputfile, "READ");
  //f->ls();
  
  TDirectory* dir = f->GetDirectory("noRebin");
  TList *list = dir->GetListOfKeys();
  TIter iter(list->MakeIterator());
  while(TObject* obj = iter()){
    TKey* theKey = (TKey*)obj;
    names.push_back(theKey->GetName());
  }

  for (auto it=names.begin(); it!=names.end(); it++) {
	int isEC, layer, phi, eta;
	std::string name = *it;

	//std::cout << "\n" << name << std::endl;

	//endcap
	std::size_t pos1 = name.find("_");
	std::size_t pos2 = name.find("_", pos1+1);
	std::string endcapstr = name.substr(pos1+1,pos2-pos1-1);
	//  std::cout << "endcapstr" << endcapstr << std::endl;
	if (endcapstr.find("Barrel")!=std::string::npos) isEC = 0;
	if (endcapstr.find("EC2")!=std::string::npos)  isEC = 2;
	if (endcapstr.find("ECm2")!=std::string::npos)  isEC = -2;
	//std::cout << "isEC= " << isEC << ", ";
	
	//layer
	std::size_t pos3 = name.find("_", pos2+1);
	std::string layerstr = name.substr(pos2+1,pos3-pos2-1);
	 // std::cout << "layerstr= " << layerstr << std::endl;
	if (endcapstr.find("EC")!=std::string::npos) {//endcap
          std::string num = layerstr.substr(1,1);
	//  std::cout << "num " << num << std::endl;
	  layer = std::stoi(num);  
	}
	else {//barrel
	  if (layerstr.find("IBL")!=std::string::npos) {
	    layer = 0;
	  }
	  else {
            std::size_t posL = layerstr.find("L");
	    std::string num = layerstr.substr(posL+1,1);
	  //  std::cout << "num " << num << std::endl;
	    layer = std::stoi(num)+1;
	  }
	}
	//std::cout << "layer= " << layer << ", ";

	//phi
	std::size_t pos4 = name.find("_", pos3+1);
	std::string phistr = name.substr(pos3+4,pos4-pos3-4);
	  //  std::cout << "phistr " << phistr << std::endl;
	phi = std::stoi(phistr);  

        //std::cout << "phi= " << phi << ", ";

	//eta
	std::string etastr = name.substr(pos4+1);
	    //std::cout << "etastr " << etastr << std::endl;
	if (etastr.find("m")!=std::string::npos) { //negative eta
          std::string num = etastr.substr(4);
	    //std::cout << "num " << num << std::endl;
	    eta = std::stoi(num)*(-1);  
	}
	else {
          std::string num = etastr.substr(3);//positive eta
	    //std::cout << "num " << num << std::endl;
	    eta = std::stoi(num);  
	}
	//std::cout << "eta= " << eta << std::endl;

        //fill the map	
        std::tuple thisTuple = make_tuple(isEC,layer,phi,eta);
	TString histname(name);
	TH1F * h1 = (TH1F*)f->Get("noRebin/"+histname);
	dEdxModule[thisTuple] = h1;
	TH1F * h2 = (TH1F*)f->Get("rebin/"+histname);
	dEdxModule_rebin[thisTuple] = h2;
  }

  for (auto it=dEdxModule.begin(); it!=dEdxModule.end(); it++) {
    std::tuple thisTuple = it->first;
    int isEC = std::get<0>(it->first);
    int layer = std::get<1>(it->first);
    int phi = std::get<2>(it->first);
    int eta = std::get<3>(it->first);
    std::tuple thisPair = make_tuple(isEC, layer);
    std::tuple thisTriplet = make_tuple(isEC, layer, phi);


    if (dEdxModule_rebin[thisTuple]->GetBinWidth(2)>0.05)
    {
	    count_rebin++;
	    if (isEC==0 && layer==0)    count_rebinIBL++;
	    if (isEC==0 && layer==1)   
	    {
		    count_rebinL0++;
		    std::cout << "rebinned in Barrel L0: " << dEdxModule_rebin[thisTuple]->GetName() << std::endl;

	    }
	    if (isEC==0 && layer==2)    count_rebinL1++;
	    if (isEC==0 && layer==3)    count_rebinL2++;
	    if (isEC!=0)    count_endcap++;
    }
    else count_noRebin++;

    //fill min/max of phi/eta
	if(minPhi.find(thisPair)==minPhi.end()) {
   	   minPhi[thisPair] = 0;
   	   maxPhi[thisPair] = 0;
	}
	if (minPhi[thisPair]>phi) minPhi[thisPair]=phi;
	if (maxPhi[thisPair]<phi) maxPhi[thisPair]=phi;
	if(minEta.find(thisPair)==minEta.end()) {
   	   minEta[thisPair] = 0;
   	   maxEta[thisPair] = 0;
	}
	if (minEta[thisPair]>eta) minEta[thisPair]=eta;
	if (maxEta[thisPair]<eta) maxEta[thisPair]=eta;
    
  }
  //f->Close();
}




//returns the bin number binX, binY of histogram hist in which the point x0,y0 is containted
//bin0 is underflow, GetNbinsX()+1 is overflow
void getBinNrXY(int x0, int y0, int& binX, int& binY, TH2F* hist) {
  binX=1;
  binY=1;
  int minX,maxX,minY,maxY;
  for (binX=1; binX<=hist->GetNbinsX(); binX++)
    {
    minX = hist->GetXaxis()->GetBinLowEdge(binX);
    maxX = minX + hist->GetXaxis()->GetBinWidth(binX);
    if ( (x0<maxX) && (x0>=minX) )
      {
        break;
      }
    }
  
  for (binY=1; binY<=hist->GetNbinsY(); binY++)
    {
    minY = hist->GetYaxis()->GetBinLowEdge(binY);
    maxY = minY + hist->GetYaxis()->GetBinWidth(binY);
    if ( (y0<maxY) && (y0>=minY) )
      {
        break;
      }
    }
  //std::cout << x0 << "," << y0 << " located in bin: " << binX << "," << binY << std::endl;
  //std::cout << "binX edges: " << minX << ", " << maxX << std::endl;
  //std::cout << "binY edges: " << minY << ", " << maxY << "\n" << std::endl;
}



void printIntArray(int array[], int size) {
      for (int i=0; i<size; i++)   std::cout << array[i] << " ";
      std::cout << std::endl;
}

double langaufun(double *x, double *par) {
 
   //Fit parameters:
   //par[0]=Width (scale) parameter of Landau density
   //par[1]=Most Probable (MP, location) parameter of Landau density
   //par[2]=Total area (integral -inf to inf, normalization constant)
   //par[3]=Width (sigma) of convoluted Gaussian function
   //
   //In the Landau distribution (represented by the CERNLIB approximation),
   //the maximum is located at x=-0.22278298 with the location parameter=0.
   //This shift is corrected within this function, so that the actual
   //maximum is identical to the MP parameter.
 
      // Numeric constants
      double invsq2pi = 0.3989422804014;   // (2 pi)^(-1/2)
      double mpshift  = -0.22278298;       // Landau maximum location
 
      // Control constants
      double np = 100.0;      // number of convolution steps
      double sc =   5.0;      // convolution extends to +-sc Gaussian sigmas
 
      // Variables
      double xx;
      double mpc;
      double fland;
      double sum = 0.0;
      double xlow,xupp;
      double step;
      double i;
 
 
      // MP shift correction
      mpc = par[1] - mpshift * par[0];
 
      // Range of convolution integral
      xlow = x[0] - sc * par[3];
      xupp = x[0] + sc * par[3];
 
      step = (xupp-xlow) / np;
 
      // Convolution integral of Landau and Gaussian by sum
      for(i=1.0; i<=np/2; i++) {
         xx = xlow + (i-.5) * step;
         fland = TMath::Landau(xx,mpc,par[0]) / par[0];
         sum += fland * TMath::Gaus(x[0],xx,par[3]);
 
         xx = xupp - (i-.5) * step;
         fland = TMath::Landau(xx,mpc,par[0]) / par[0];
         sum += fland * TMath::Gaus(x[0],xx,par[3]);
      }
 
      return (par[2] * step * sum * invsq2pi / par[3]);
}


void initHistograms(int isEC, int layer, int nbinPhi, int minPhi, int  maxPhi, int nbinEta, int minEta, int maxEta) {
  std::tuple thisPair = make_tuple(isEC,layer);
  TString plotName;
  formTitle(plotName, isEC, layer);

  std::cout << "Initializing TH2F MPV" << plotName << std::endl;
  MPV[thisPair] = new TH2F("MPV_"+plotName, "MPV_"+plotName,  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);
  MPVerr[thisPair] = new TH2F("MPVerr_"+plotName, "MPVerr_"+plotName,  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);
  entries[thisPair] = new TH2F("entries_"+plotName, "entries_"+plotName,  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);
  redChiSquare[thisPair] = new TH2F("redChi_"+plotName, "redChi_"+plotName,  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);

  MPV_rebin[thisPair] = new TH2F("MPV_"+plotName+"_rebin", "MPV_"+plotName+"_rebin",  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);
  MPVerr_rebin[thisPair] = new TH2F("MPVerr_"+plotName+"_rebin", "MPVerr_"+plotName+"_rebin",  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);
  entries_rebin[thisPair] = new TH2F("entries_"+plotName+"_rebin", "entries_"+plotName+"_rebin",  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);
  redChiSquare_rebin[thisPair] = new TH2F("redChi_"+plotName+"_rebin", "redChi_"+plotName+"_rebin",  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);

  MPV[thisPair]->GetXaxis()->SetTitle("Phi");
  MPV[thisPair]->GetYaxis()->SetTitle("Eta");
  MPV[thisPair]->GetZaxis()->SetTitle("MPV");

  MPVerr[thisPair]->GetXaxis()->SetTitle("Phi");
  MPVerr[thisPair]->GetYaxis()->SetTitle("Eta");
  MPVerr[thisPair]->GetZaxis()->SetTitle("MPVerr");

  entries[thisPair]->GetXaxis()->SetTitle("Phi");
  entries[thisPair]->GetYaxis()->SetTitle("Eta");
  entries[thisPair]->GetZaxis()->SetTitle("entries");

  redChiSquare[thisPair]->GetXaxis()->SetTitle("Phi");
  redChiSquare[thisPair]->GetYaxis()->SetTitle("Eta");
  redChiSquare[thisPair]->GetZaxis()->SetTitle("chisquare/NdoF");


  MPV_rebin[thisPair]->GetXaxis()->SetTitle("Phi");
  MPV_rebin[thisPair]->GetYaxis()->SetTitle("Eta");
  MPV_rebin[thisPair]->GetZaxis()->SetTitle("MPV");

  MPVerr_rebin[thisPair]->GetXaxis()->SetTitle("Phi");
  MPVerr_rebin[thisPair]->GetYaxis()->SetTitle("Eta");
  MPVerr_rebin[thisPair]->GetZaxis()->SetTitle("MPVerr");

  entries_rebin[thisPair]->GetXaxis()->SetTitle("Phi");
  entries_rebin[thisPair]->GetYaxis()->SetTitle("Eta");
  entries_rebin[thisPair]->GetZaxis()->SetTitle("entries");

  redChiSquare_rebin[thisPair]->GetXaxis()->SetTitle("Phi");
  redChiSquare_rebin[thisPair]->GetYaxis()->SetTitle("Eta");
  redChiSquare_rebin[thisPair]->GetZaxis()->SetTitle("chisquare/NdoF");
	  // std::cout << plotName << ", minPhi " << minPhi << ", maxPhi " << maxPhi << ", nbinPhi " << nbinPhi << std::endl; 
	  // std::cout << plotName << ", minEta " << minEta << ", maxEta " << maxEta << ", nbinEta " << nbinEta << std::endl; 
}

void step2(TString type)
{
        inputfile.Form("step1.root");//, type.Data());
	loadMap(type);
	
        histCount_rebin->Fill(count_rebin);
        histCount_noRebin->Fill(count_noRebin);


TTree* tree = new TTree("tree", "tree");
int Tent=-10;
int TisEc=-10;
int Tlayer=-10;
int Tphi=-10;
int Teta=-10;
//paramaters of fit without rebin
float Tmean=-10; //MPV from fit, no rebin
float TmeanErr=-10; //error of MPV from fit
float Tsigma=-10;
float TsigmaErr=-10;
float Tchisquare=-10;
float TredChisquare=-10; //reduced chi square
int Tndof=-10;
int TfitStatus=-10;
float TM=-10;
float TN=-10;
//paramaters of fit wit rebin
float TmeanR=-10; //MPV from fit, no rebin
float TmeanErrR=-10; //error of MPV from fit
float TsigmaR=-10;
float TsigmaErrR=-10;
float TchisquareR=-10;
float TredChisquareR=-10; //reduced chi square
int TndofR=-10;
int TfitStatusR=-10;
float TMR=-10;
float TNR=-10;

tree->Branch("ent", &Tent);
tree->Branch("isEC", &TisEc);
tree->Branch("layer", &Tlayer);
tree->Branch("phi", &Tphi);
tree->Branch("eta", &Teta);
tree->Branch("mean", &Tmean);
tree->Branch("meanErr", &TmeanErr);
tree->Branch("sigma", &Tsigma);
tree->Branch("sigmaErr", &TsigmaErr);
tree->Branch("chisquare", &Tchisquare);
tree->Branch("redChisquare", &TredChisquare);
tree->Branch("dof", &Tndof);
tree->Branch("fitStatus", &TfitStatus);
tree->Branch("M", &TM);
tree->Branch("N", &TN);
tree->Branch("meanR", &TmeanR);
tree->Branch("meanErrR", &TmeanErrR);
tree->Branch("sigmaR", &TsigmaR);
tree->Branch("sigmaErrR", &TsigmaErrR);
tree->Branch("chisquareR", &TchisquareR);
tree->Branch("redChisquareR", &TredChisquareR);
tree->Branch("dofR", &TndofR);
tree->Branch("fitStatusR", &TfitStatusR);
tree->Branch("MR", &TMR);
tree->Branch("NR", &TNR);



	std::cout << "number of rebinned histograms: " << count_rebin << std::endl;
	std::cout << "of which in Barrel IBL: " << count_rebinIBL << std::endl;
	std::cout << "of which in Barrel L0: " << count_rebinL0 << std::endl;
	std::cout << "of which in Barrel L1: " << count_rebinL1 << std::endl;
	std::cout << "of which in Barrel L2: " << count_rebinL2 << std::endl;
	std::cout << "of which in Endcap: " << count_endcap << std::endl;
	std::cout << "number of not rebinned histograms: " << count_noRebin << std::endl;

    //================================= PRINT PHI-ETA MAP OF MODULES TO FILE ==========================================================
    //to check that correspond to the map produced in step1 (macro.C) and I did not map wrong the values of isEC,layer,phi,eta
    //CHECK IS OK!!
    ofstream myfile;//print phi,eta for each module
    myfile.open ("phi-eta_map_step2.txt");

   std::map<std::tuple<int,int,int>,std::vector<int>> etaMap; //etaMap[IsEndcap][hitLayer][phi] --> vector of eta values
    //fill etaMap
    for (auto it = dEdxModule.begin(); it!= dEdxModule.end(); it++)  {
      int isEC = std::get<0>(it->first);
      int layer = std::get<1>(it->first);
      int phi = std::get<2>(it->first);
      int eta = std::get<3>(it->first);
      std::tuple thisTriplet = make_tuple(isEC,layer,phi);
      etaMap[thisTriplet].push_back(eta);
    }
    for (auto it = etaMap.begin(); it!= etaMap.end(); it++)  {
      int isEC = std::get<0>(it->first);
      int layer = std::get<1>(it->first);
      int phi = std::get<2>(it->first);
      std::tuple thisTriplet = make_tuple(isEC,layer,phi);
      std::sort(etaMap[thisTriplet].begin(), etaMap[thisTriplet].end());
      auto etaVec = etaMap[thisTriplet];

      myfile << "\n\nisEC=" << isEC << ", layer=" << layer << ", phi=" << phi << "\n";
      myfile << "\teta= " ;
      for (auto el=etaVec.begin(); el!=etaVec.end(); el++) {
        myfile << *el << " " ; 
      }
      for (auto el=etaVec.begin(); el!=etaVec.end(); el++) {
	int eta = *el;
        std::tuple thisTuple = make_tuple(isEC,layer,phi,eta);
        myfile << dEdxModule[thisTuple]->GetName() << " " ;
      }
    }
    myfile.close();

/////////////////////////////////// DO FITS ///////////////////////////////

  TString outputfile;
  outputfile.Form("step2_%s.root", type.Data());
  TFile *myOutFile = TFile::Open(outputfile,"RECREATE");
  myOutFile->mkdir("rebin");
  myOutFile->mkdir("noRebin");


    for (auto it = dEdxModule.begin(); it!= dEdxModule.end(); it++)  {
	int isEC = std::get<0>(it->first);
	int layer = std::get<1>(it->first);
	int phi = std::get<2>(it->first);
	int eta = std::get<3>(it->first);
	 
      //tree variables
      Tent = it->second->GetEntries();
      TisEc = isEC;
      Tlayer = layer;
      Tphi = phi;
      Teta = eta;


      std::tuple thisTuple = make_tuple(isEC,layer,phi,eta);
      TH1F* H_dEdx = it->second;
      TH1F* H_dEdx_rebin = dEdxModule_rebin[thisTuple];

      //save dEdxModule to file before any rebinning
      myOutFile->cd(); //return to top directory
      gStyle->SetOptFit(1);

  float M,N;
  if (type == "gaus")
  {
        M = 0.7; //left limit of fit range
        N = 0.7; //right limit of fit range
  }
  if (type == "landau")
  {
        M = 0.8; //left limit of fit range
        N = 2.5; //right limit of fit range
  }
  if (type == "langaus")
  {
        M = 0.8; //left limit of fit range
        N = 2.2; //right limit of fit range
  }


  //============ do fits BEFORE REBIN ==============
        int bin1 = H_dEdx->FindFirstBinAbove(H_dEdx->GetMaximum()/2);
        int bin2 = H_dEdx->FindLastBinAbove(H_dEdx->GetMaximum()/2);
        double fwhm = H_dEdx->GetBinCenter(bin2) - H_dEdx->GetBinCenter(bin1);
        float bin_max = H_dEdx->GetBinCenter(H_dEdx->GetMaximumBin()) ;
  //      cout << "Maximum is at " << bin_max << endl ;
  //      cout << "FWHM = " << fwhm << endl;
  
        //Define fit interval
        float bin1_fit = bin_max-M*(fwhm/2) ;
        float bin2_fit = bin_max+N*(fwhm/2) ;
      
  TF1* fit_fun;
  if (type == "gaus")
  {
        //Define the fit function
        fit_fun = new TF1("fit_fun","gaus",bin1_fit,bin2_fit);
        fit_fun->SetLineColor(kRed);
        fit_fun->SetNpx(1000);

        //initialize parameters
        fit_fun->SetParameter(1,H_dEdx->GetBinCenter(bin_max)); //initialize MPV to bin center of bin with maximum 
        fit_fun->SetParameter(2,fwhm/2.35); //initialize sigma from fwhm
  }
  if (type == "landau")
  {
        //Define the fit function
        fit_fun = new TF1("fit_fun","landau",bin1_fit,bin2_fit);
        fit_fun->SetLineColor(kRed);
        fit_fun->SetNpx(1000);
  
        //initialize parameters
        fit_fun->SetParameter(1,H_dEdx->GetBinCenter(bin_max)); //initialize MPV to bin center of bin with maximum 
        fit_fun->SetParameter(2,fwhm); //initialize sigma to fwhm
  }
  if (type == "langaus")
  {
        //Define the fit function
        fit_fun = new TF1("fit_fun",langaufun,bin1_fit,bin2_fit,4);
        fit_fun->SetLineColor(kRed);
        fit_fun->SetNpx(1000);

        fit_fun->SetParNames("sigma_landau","MPV","area","sigma_gaus");
        fit_fun->SetParameters(0.07,H_dEdx->GetBinCenter(bin_max),0.05,0.1);
  }
  
        //Fit the histogram in the specified range
        auto ff = it->second->Fit("fit_fun","RQ");
        redChiSquareModule[thisTuple] = fit_fun->GetChisquare()/fit_fun->GetNDF(); 
        entriesModule[thisTuple] = it->second->GetEntries(); 
        MPVModule[thisTuple] = fit_fun->GetParameter(1); 
  
  
         //Print useful info of the fit
  //      std::cout << fit_fun->GetChisquare() << " " << fit_fun->GetNDF() << " " ;
  //      std::cout  << fit_fun->GetChisquare()/fit_fun->GetNDF() << " "  ;
  //      std::cout  << fit_fun->GetParameter(0) << " " << fit_fun->GetParError(0) << " " ;
  //      std::cout  << fit_fun->GetParameter(1) << " " << fit_fun->GetParError(1) << " " ;
  //      std::cout  << fit_fun->GetParameter(2) << " " << fit_fun->GetParError(2) << std::endl ;
  
      float MPVerrValue = fit_fun->GetParError(1);
      MPVerrModule[thisTuple] = MPVerrValue; 


	//tree variables
        TM = M;
        TN = N;
	Tmean = fit_fun->GetParameter(1);
	TmeanErr = MPVerrValue;
	Tsigma = fit_fun->GetParameter(2);
	TsigmaErr = fit_fun->GetParError(2);
	if (type == "langaus")
	{
	  Tsigma = fit_fun->GetParameter(0); //sigma_landau
	  TsigmaErr = fit_fun->GetParError(0); //sigma_landau error
	}
	Tchisquare = fit_fun->GetChisquare();
	TredChisquare = fit_fun->GetChisquare()/fit_fun->GetNDF();
	Tndof = fit_fun->GetNDF();
	//TfitStatus = ff->Status();

  //============ do fits AFTER REBIN ==============
        bin1 = H_dEdx_rebin->FindFirstBinAbove(H_dEdx_rebin->GetMaximum()/2);
        bin2 = H_dEdx_rebin->FindLastBinAbove(H_dEdx_rebin->GetMaximum()/2);
        fwhm = H_dEdx_rebin->GetBinCenter(bin2) - H_dEdx_rebin->GetBinCenter(bin1);
        bin_max = H_dEdx_rebin->GetBinCenter(H_dEdx_rebin->GetMaximumBin()) ;
  //      cout << "Maximum is at " << bin_max << endl ;
  //      cout << "FWHM = " << fwhm << endl;
  
        //Define fit interval
        bin1_fit = bin_max-M*(fwhm/2) ;
        bin2_fit = bin_max+N*(fwhm/2) ;
      
  TF1* fit_fun_rebin;
  if (type == "gaus")
  {
        //Define the fit function
        fit_fun_rebin = new TF1("fit_fun_rebin","gaus",bin1_fit,bin2_fit);
        fit_fun_rebin->SetLineColor(kRed);
        fit_fun_rebin->SetNpx(1000);

        //initialize parameters
        fit_fun_rebin->SetParameter(1,H_dEdx_rebin->GetBinCenter(bin_max)); //initialize MPV to bin center of bin with maximum 
        fit_fun_rebin->SetParameter(2,fwhm/2.35); //initialize sigma from fwhm
  }
  if (type == "landau")
  {
        //Define the fit function
        fit_fun_rebin = new TF1("fit_fun_rebin","landau",bin1_fit,bin2_fit);
        fit_fun_rebin->SetLineColor(kRed);
        fit_fun_rebin->SetNpx(1000);
  
        //initialize parameters
        fit_fun_rebin->SetParameter(1,H_dEdx_rebin->GetBinCenter(bin_max)); //initialize MPV to bin center of bin with maximum 
        fit_fun_rebin->SetParameter(2,fwhm); //initialize sigma to fwhm
  }
  if (type == "langaus")
  {
        //Define the fit function
        fit_fun_rebin = new TF1("fit_fun_rebin",langaufun,bin1_fit,bin2_fit,4);
        fit_fun_rebin->SetLineColor(kRed);
        fit_fun_rebin->SetNpx(1000);

        fit_fun_rebin->SetParNames("sigma_landau","MPV","area","sigma_gaus");
        fit_fun_rebin->SetParameters(0.07,H_dEdx_rebin->GetBinCenter(bin_max),0.05,0.1);
  }
  
        //Fit the histogram in the specified range
        ff = H_dEdx_rebin->Fit("fit_fun_rebin","RQ");
        redChiSquareModule_rebin[thisTuple] = fit_fun_rebin->GetChisquare()/fit_fun_rebin->GetNDF(); 
        entriesModule_rebin[thisTuple] = H_dEdx_rebin->GetEntries(); 
        MPVModule_rebin[thisTuple] = fit_fun_rebin->GetParameter(1); 
  
  
         //Print useful info of the fit
  //      std::cout << fit_fun_rebin->GetChisquare() << " " << fit_fun_rebin->GetNDF() << " " ;
  //      std::cout  << fit_fun_rebin->GetChisquare()/fit_fun_rebin->GetNDF() << " "  ;
  //      std::cout  << fit_fun_rebin->GetParameter(0) << " " << fit_fun_rebin->GetParError(0) << " " ;
  //      std::cout  << fit_fun_rebin->GetParameter(1) << " " << fit_fun_rebin->GetParError(1) << " " ;
  //      std::cout  << fit_fun_rebin->GetParameter(2) << " " << fit_fun_rebin->GetParError(2) << std::endl ;
        
      float MPVerrValue_rebin = fit_fun_rebin->GetParError(1);
      MPVerrModule_rebin[thisTuple] = MPVerrValue_rebin; 

	//tree variables
        //tree variables
        TMR = M;
        TNR = N;
	TmeanR = fit_fun_rebin->GetParameter(1);
	TmeanErrR = MPVerrValue;
	TsigmaR = fit_fun_rebin->GetParameter(2);
	TsigmaErrR = fit_fun_rebin->GetParError(2);
	if (type == "langaus")
	{
	  TsigmaR = fit_fun_rebin->GetParameter(0); //sigma_landau
	  TsigmaErrR = fit_fun_rebin->GetParError(0); //sigma_landau error
	}
	TchisquareR = fit_fun_rebin->GetChisquare();
	TredChisquareR = fit_fun_rebin->GetChisquare()/fit_fun_rebin->GetNDF();
	TndofR = fit_fun_rebin->GetNDF();
	//TfitStatusR = ff->Status();

    myOutFile->cd("noRebin");
    H_dEdx->Write();
    myOutFile->cd();
    myOutFile->cd("rebin");
    H_dEdx_rebin->Write();
    myOutFile->cd();

    tree->Fill();

/////////////////////////////////////////// check axis bins for MPV &co. plots //////////////////////////////////////////////////////////
	TString plotName; //name of histogram in MPV (et similar) plots, set for a pair (isEC, layer)
	std::tuple thisPair = make_tuple(isEC, layer);
        std::tuple thisTriplet = make_tuple(isEC, layer, phi);
	if (minPhi[thisPair]>phi) minPhi[thisPair]=phi;
	if (minEta[thisPair]>eta) minEta[thisPair]=eta;
	if (maxPhi[thisPair]<phi) maxPhi[thisPair]=phi;
	if (maxEta[thisPair]<eta) maxEta[thisPair]=eta;
/////////////////////////////////////////////////////////////////////////////////////////////////////////////

    }//loop over map dEdxModule
    
   tree->Write();

///////////////////////////////// END FITS ////////////////////////////////


//========================================== initialize MPV &co. plots ===================================================    
    for (auto it = minPhi.begin(); it!= minPhi.end(); it++)  {
	auto thisPair = it->first;
	if(MPV.find(thisPair)==MPV.end()) {
           int isEC = std::get<0>(it->first);
           int layer = std::get<1>(it->first);
        std::cout << "(isEC, layer) = " << isEC << ", " << layer << std::endl;
	   int nbinPhi = maxPhi[thisPair]-minPhi[thisPair]+1;
	   int nbinEta = maxEta[thisPair]-minEta[thisPair]+1;
	   initHistograms(isEC, layer,  nbinPhi, minPhi[thisPair], maxPhi[thisPair]+1,  nbinEta, minEta[thisPair], maxEta[thisPair]+1);
	}
    }//loop over map MPV


    for (auto it = dEdxModule.begin(); it!= dEdxModule.end(); it++)  {
      int isEC = std::get<0>(it->first);
      int layer = std::get<1>(it->first);
      int phi = std::get<2>(it->first);
      int eta = std::get<3>(it->first);
      std::tuple thisTuple = make_tuple(isEC,layer,phi,eta);
      std::tuple thisPair = make_tuple(isEC,layer);
      int binPhi, binEta;
      getBinNrXY(phi, eta, binPhi, binEta, MPV[thisPair]);
      if(MPV.find(thisPair)!=MPV.end()) {
        MPV[thisPair]->SetBinContent(binPhi, binEta, MPVModule[thisTuple]);
        MPVerr[thisPair]->SetBinContent(binPhi, binEta, MPVerrModule[thisTuple]);
        MPV_rebin[thisPair]->SetBinContent(binPhi, binEta, MPVModule_rebin[thisTuple]);
        MPVerr_rebin[thisPair]->SetBinContent(binPhi, binEta, MPVerrModule_rebin[thisTuple]);
      }
      if(entries.find(thisPair)!=entries.end()) {
        entries[thisPair]->SetBinContent(binPhi, binEta, entriesModule[thisTuple]);
        entries_rebin[thisPair]->SetBinContent(binPhi, binEta, entriesModule_rebin[thisTuple]);
      }
      if(redChiSquare.find(thisPair)!=redChiSquare.end()) {
        redChiSquare[thisPair]->SetBinContent(binPhi, binEta, redChiSquareModule[thisTuple]);
        redChiSquare_rebin[thisPair]->SetBinContent(binPhi, binEta, redChiSquareModule_rebin[thisTuple]);
      }
      //std::cout << phi << "," << eta << " located in bin: " << binPhi << "," << binEta << std::endl;
      //std::cout << "phi, eta: " << phi << ", " << eta << std::endl;
      //std::cout << "MPVModule: " << MPVModule[thisTuple] << std::endl;
      //std::cout << "GetBinContent" << MPV[thisPair]->GetBinContent(phi, eta) << std::endl;
    }
    for (auto it = MPV.begin(); it!= MPV.end(); it++)  {
      auto thisPair = it->first;
      auto histMPV = it->second;
      auto histMPVerr = MPVerr[thisPair];
      auto histRedChi = redChiSquare[thisPair];
      auto histEntries = entries[thisPair];
      auto histMPV_rebin = MPV_rebin[thisPair];
      auto histMPVerr_rebin = MPVerr_rebin[thisPair];
      auto histRedChi_rebin = redChiSquare_rebin[thisPair];
      auto histEntries_rebin = entries_rebin[thisPair];
      //std::cout << "GetBinContent(0,0)" << MPV[thisPair]->GetBinContent(0,0) << std::endl;
      //TString basedir = "folderOutput/";
      TString basedir;
      basedir.Form("folderOutput_step2_%s/", type.Data());
      if (!fs::is_directory(basedir.Data()) || !fs::exists(basedir.Data())) { // Check if src folder exists
        fs::create_directory(basedir.Data()); // create folder
      }
      TString dotroot = ".root";
      TString dotpng = ".png";
      TString dotpdf = ".pdf";

      //myOutFile->cd("noRebin");
      histMPV->Write();
      histMPV->SaveAs(basedir+histMPV->GetName()+dotroot); 
      histMPV->SaveAs(basedir+histMPV->GetName()+dotpng); 
      histMPV->SaveAs(basedir+histMPV->GetName()+dotpdf); 

      histMPVerr->Write();
      histMPVerr->SaveAs(basedir+histMPVerr->GetName()+dotroot); 
      histMPVerr->SaveAs(basedir+histMPVerr->GetName()+dotpng); 
      histMPVerr->SaveAs(basedir+histMPVerr->GetName()+dotpdf); 

      histRedChi->Write();
      histRedChi->SaveAs(basedir+histRedChi->GetName()+dotroot); 
      histRedChi->SaveAs(basedir+histRedChi->GetName()+dotpng); 
      histRedChi->SaveAs(basedir+histRedChi->GetName()+dotpdf); 

      histEntries->Write();
      histEntries->SaveAs(basedir+histEntries->GetName()+dotroot); 
      histEntries->SaveAs(basedir+histEntries->GetName()+dotpng); 
      histEntries->SaveAs(basedir+histEntries->GetName()+dotpdf); 

      //myOutFile->cd();
      //myOutFile->cd("rebin");
      histMPV_rebin->Write();
      histMPV_rebin->SaveAs(basedir+histMPV_rebin->GetName()+dotroot); 
      histMPV_rebin->SaveAs(basedir+histMPV_rebin->GetName()+dotpng); 
      histMPV_rebin->SaveAs(basedir+histMPV_rebin->GetName()+dotpdf); 

      histMPVerr_rebin->Write();
      histMPVerr_rebin->SaveAs(basedir+histMPVerr_rebin->GetName()+dotroot); 
      histMPVerr_rebin->SaveAs(basedir+histMPVerr_rebin->GetName()+dotpng); 
      histMPVerr_rebin->SaveAs(basedir+histMPVerr_rebin->GetName()+dotpdf); 

      histRedChi_rebin->Write();
      histRedChi_rebin->SaveAs(basedir+histRedChi_rebin->GetName()+dotroot); 
      histRedChi_rebin->SaveAs(basedir+histRedChi_rebin->GetName()+dotpng); 
      histRedChi_rebin->SaveAs(basedir+histRedChi_rebin->GetName()+dotpdf); 

      histEntries_rebin->Write();
      histEntries_rebin->SaveAs(basedir+histEntries_rebin->GetName()+dotroot); 
      histEntries_rebin->SaveAs(basedir+histEntries_rebin->GetName()+dotpng); 
      histEntries_rebin->SaveAs(basedir+histEntries_rebin->GetName()+dotpdf); 

      histCount_rebin->Write();
      histCount_noRebin->Write();
      myOutFile->cd();

      //std::cout << histMPV->GetName() << "nbinsX, nbinsY: " << histMPV->GetNbinsX() << ", " << histMPV->GetNbinsY() << std::endl;
    }


   //Save the plots
   //c2->Write();
   //c3->Write();
   //c4->Write();
   //c5->Write();
   myOutFile->Close();

}//step3.C







