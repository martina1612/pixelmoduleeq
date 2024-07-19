
#include "TFile.h"
#include "TH1F.h"
#include "TTreeReader.h"
#include "TTreeReaderValue.h"
#include "TString.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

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






//======================================== HISTS ===================================================================
   std::map<std::tuple<int,int>,TH2F*> MPV; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> MPVerr; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> entries; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> redChiSquare; //MPV[IsEndcap][hitLayer]

   std::map<std::tuple<int,int>,TH2F*> MPV_rebin; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> MPVerr_rebin; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> entries_rebin; //MPV[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,TH2F*> redChiSquare_rebin; //MPV[IsEndcap][hitLayer]
//=================================================================================================================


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


void step1(){

// to compute the dE/dx for layer

 // gROOT->LoadMacro("/afs/cern.ch/user/g/gemmec/AtlasStyle/AtlasStyle.C");
 // gROOT->LoadMacro("/afs/cern.ch/user/g/gemmec/AtlasStyle/AtlasUtils.C");
 // AtlasStyle();
  float energyPair = 3.68e-6; //! 
  float sidensity = 2.329; //!
  float m_conversionfactor=energyPair/(sidensity); //!
  float Pixel_sensorthickness=.025; //! 
  float IBL_3D_sensorthickness=.023; //! 
  float IBL_PLANAR_sensorthickness=.020; //!

	TString filename;
// TFile *myFile  = TFile::Open("/eos/atlas/atlascerngroupdisk/det-pix/offline/tuples/data/data23_900GeV/trktree-data23_900GeV.00460009.physics_MinBias.daq.RAW._lb019X.f1316.DAOD_IDTRKVALID.root");
 TFile *myFile  = TFile::Open("/eos/atlas/atlascerngroupdisk/det-pix/offline/tuples/data/data23_13p6TeV/trktree-data23_13p6TeV.00452241.physics_Main.daq.RAW.f1316.DAOD_IDTRKVALID.root");

// Montecarlo 
//TFile::Open("/eos/atlas/atlascerngroupdisk/det-pix/offline/tuples/MC/trktree-mc23_13p6TeV.JZX.IBLPL_5_5E14_400V.root");
//TFile::Open("/eos/atlas/atlascerngroupdisk/det-pix/offline/tuples/MC/trktree-mc23_13p6TeV.JZX.TestFluenceVsZ_400V.root");
//TFile *myFile  = TFile::Open("/eos/atlas/atlascerngroupdisk/det-pix/offline/tuples/MC/trktree-mc23_900GeV.800831.Py8EG_minbias_inelastic_highjetphotonlepton.evgen.HITS.e8453_s3802_r14327.RadDamage.IBLPL_1_3E15_450V_IBL3D_7_5E14_60V_BL_1_1E15_450V.PixelNNCalibJSON-SIM-RUN3-2023-03.DAOD_IDTIDE.root");

 std::cout << "Opening file: " << myFile << std::endl;

	TTreeReader myReader("trktree", myFile);
	TTreeReaderValue<float> trackD0(myReader, "trackD0");
	TTreeReaderValue<float> trackZ0(myReader, "trackZ0");
	TTreeReaderValue<float> trackPt(myReader, "trackPt");
	TTreeReaderValue<float> trackEta(myReader, "trackEta");
	TTreeReaderValue<float> trackTheta(myReader, "trackTheta");
	TTreeReaderValue<float> trackdEdx(myReader, "trackPixeldEdx");
	TTreeReaderValue<int>  trackNPixelHits(myReader, "trackNPixelHits");
	TTreeReaderValue<int>  trackNSCTHits(myReader, "trackNSCTHits");
 	TTreeReaderValue<int> trackNPixelHoles(myReader, "trackNPixelHoles");
  	TTreeReaderValue<int> trackNPixelLayers(myReader, "trackNPixelLayers");
        TTreeReaderValue<int> trackNPixelOutliers(myReader, "trackNPixelOutliers");
        TTreeReaderValue<int> trackNIBLHits(myReader, "trackNIBLHits");
	TTreeReaderValue<int> trackNPixeldEdx(myReader, "trackNPixeldEdx");
 	TTreeReaderValue<int> hitSplitIBL(myReader, "hitSplitIBL");
 	TTreeReaderValue<int> hitSplitBL(myReader, "hitSplitBL");
 	TTreeReaderValue<int> hitSplitL2(myReader, "hitSplitL2");
 	TTreeReaderValue<int> hitSplitL3(myReader, "hitSplitL3");
 	TTreeReaderValue<int> trackNSharedIBLHits(myReader, "trackNSharedIBLHits");
 	TTreeReaderValue<int> trackNSharedBLHits(myReader, "trackNSharedBLHits");
   
   
	//TTreeReaderValue<vector<float>> hitCharge(myReader, "hitCharge");
	//TTreeReaderValue<vector<int>> hitToT(myReader, "hitToT");
	TTreeReaderValue<vector<int>> hitIsEndCap(myReader, "hitIsEndCap");
   TTreeReaderValue<vector<int>> hitIsHole(myReader, "hitIsHole");
   TTreeReaderValue<vector<int>> hitIsOutlier(myReader, "hitIsOutlier");
   TTreeReaderValue<vector<int>> hitIs3D(myReader, "hitIs3D");
   TTreeReaderValue<vector<int>> hitIsIBL(myReader, "hitIsIBL");
   TTreeReaderValue<vector<int>> hitLayer(myReader, "hitLayer");
   TTreeReaderValue<vector<float>> hitCharge(myReader, "hitCharge");
   TTreeReaderValue<vector<int>> hitToT(myReader, "hitToT");
   TTreeReaderValue<vector<int>> hitLVL1A(myReader, "hitLVL1A");
   TTreeReaderValue<vector<int>> hitNPixel(myReader, "hitNPixel");
   TTreeReaderValue<vector<int>> hitNPixelX(myReader, "hitNPixelX");
   TTreeReaderValue<vector<int>> hitNPixelY(myReader, "hitNPixelY");
   TTreeReaderValue<vector<int>> hitEtaModule(myReader, "hitEtaModule");
   TTreeReaderValue<vector<int>> hitPhiModule(myReader, "hitPhiModule");
   TTreeReaderValue<vector<float>>  trkPhiOnSurface(myReader, "trkPhiOnSurface");
   TTreeReaderValue<vector<float>>  trkThetaOnSurface(myReader, "trkThetaOnSurface");
	
	
   int nSplit, nShared, nGoodClusters;
   int nTr = 0;
   float pt = -10.0;
   int nTrSS = 0;
   int nTrFewSiHits = 0;
   float hot_Alpha, dEdxValue;
   int i_theta;

//====================================== COUNTERS ============================================================================
   int nIsEndcap = 0;

//======================================== HISTS ===================================================================
   TH1F *h1_isEndCap   	= new TH1F("h1_isEndCap","h1_isEndCap",11,-5,5);
   TH1F *h1_layer   	= new TH1F("h1_layer","h1_layer",11,0,11);
   TH1F *h1_etaModule  	= new TH1F("h1_etaModule","h1_etaModule",42,-20,21);
   TH1F *h1_phiModule  	= new TH1F("h1_phiModule","h1_phiModule",101,0,101);
   TH1F *h1_redChiSquare= new TH1F("h1_redChiSquare","h1_redChiSquare",101,0,100);
   TH1I *h1_entries  	= new TH1I("h1_entries","h1_entries",50000000,0,50000000);
   TH1I *h1_nEvents  	= new TH1I("nEvents","nEentries",50000000,0,50000000);
   TH1I *h1_nTracks  	= new TH1I("nTracks","nTracks",50000000,0,50000000);
   TH1I *h1_pt  	= new TH1I("pt","pt",1000,0,100);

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

   //std::map<std::tuple<int,int>,TH2F*> MPV; //MPV[IsEndcap][hitLayer]
   //std::map<std::tuple<int,int>,TH2F*> entries; //MPV[IsEndcap][hitLayer]
   //std::map<std::tuple<int,int>,TH2F*> redChiSquare; //MPV[IsEndcap][hitLayer]

   std::map<std::tuple<int,int>,int> minPhi; //minPhi[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,int> maxPhi; //maxPhi[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,int> minEta; //minEta[IsEndcap][hitLayer]
   std::map<std::tuple<int,int>,int> maxEta; //maxEta[IsEndcap][hitLayer]
//=================================================================================================================

   int nEvents=0;
   
//=============================================== LOOP OVER TRACKS ============================================================
   //while (myReader.Next()&&nTr<1000000000) {
   while (myReader.Next()) {
	   //if(nTr>10000) break; // run on less events for code development
	TString moduleName; //name of histogram in dEdxModule, set by four numbers (isEC, layer, eta, phi)
  //loop on tracks
	nTr= nTr+1; 
	pt = *trackPt;
	if(nTr%100000== 0)std::cout << nTr << std::endl;
	nGoodClusters = 0; 
	nTrFewSiHits = 0;
	nSplit = 0;
	nShared = 0;	
	nSplit= *hitSplitIBL + *hitSplitBL +  *hitSplitL2 + *hitSplitL3;
	nShared = *trackNSharedIBLHits + *trackNSharedBLHits;
	// Cuts on track Quality ========
	if(nSplit!=0  || nShared !=0) {nTrSS = nTrSS+1;  continue;}
	if((*trackNPixelHits + *trackNIBLHits + *trackNSCTHits)<7){ nTrFewSiHits = nTrFewSiHits+1;  continue;}
	//if(fabs((*trackD0))> 1.5 || fabs((*trackZ0)*sin(*trackTheta)) > 1.5)continue;	
	if(fabs((*trackD0))> 1.5)continue;	
//a        if(fabs((*trackEta))> 1.6)continue;
        if((*trackPt)< 2)continue;
        h1_pt->Fill(pt);

	//increase event counter after cuts
	nEvents++;
					
	for(Int_t il = 0; il < hitLayer->size() ; il++){

	h1_isEndCap->Fill(hitIsEndCap->at(il)); 
	h1_layer->Fill(hitLayer->at(il));
	h1_etaModule->Fill(hitEtaModule->at(il));
	h1_phiModule->Fill(hitPhiModule->at(il));

	int isEC = hitIsEndCap->at(il);  
	int layer = hitLayer->at(il);
	int phi = hitPhiModule->at(il); 
	int eta = hitEtaModule->at(il);
	std::tuple thisTuple = make_tuple(isEC,layer,phi,eta);
	std::tuple thisPair = make_tuple(isEC, layer);
        TString basename;
	formTitle(basename, isEC, layer);
	moduleName.Form("dEdx_%s_phi%i_eta%i", basename.Data(), phi, eta);
	std::cout << "moduleName: " << moduleName << std::endl;
	std::cout << "phi: " << phi << ", eta: " << eta << "\n" << std::endl;
	//moduleName.Form("dEdx_EC%i_L%i_phi%i_eta%i", isEC, layer, phi, eta);
	moduleName.ReplaceAll("-","m");

	if(dEdxModule.find(thisTuple)==dEdxModule.end()) {
	   //moduleName.Form("dEdx_EC%i_L%i_phi%i_eta%i", isEC, layer, phi, eta);
	   //moduleName.ReplaceAll("-","m");
	   //if (isEC==0 && layer==0) { 
 	     std::cout << "Initializing TH1F " << moduleName << std::endl;
	   //}
   	   dEdxModule[thisTuple] = new TH1F(moduleName,moduleName,200,0,10);
   	   dEdxModule_rebin[thisTuple] = new TH1F(moduleName+"_rebin",moduleName+"_rebin",200,0,10);
	}

	if(minPhi.find(thisPair)==minPhi.end()) {
   	   minPhi[thisPair] = 0;
   	   maxPhi[thisPair] = 0;
   	   minEta[thisPair] = 0;
   	   maxEta[thisPair] = 0;
	}




        //loop on pixel hits in track
	if(hitCharge->at(il)>0){
		nGoodClusters =  nGoodClusters+1;	 

	hot_Alpha=atan(sqrt(tan(trkPhiOnSurface->at(il))*tan(trkPhiOnSurface->at(il))+tan(trkThetaOnSurface->at(il))*tan(trkThetaOnSurface->at(il))));	
	// check IBL information is redundant
	// if(hitLayer->at(il)==0&&hitIsIBL->at(il)!=1&&abs(hitIsEndCap->at(il))!=2)std::cout<< "??? " << std::endl;
	 if(hitIsIBL->at(il)){
	 	if (hitIs3D->at(il)){dEdxValue=hitCharge->at(il)*m_conversionfactor/IBL_3D_sensorthickness*cos(hot_Alpha);}
		else {dEdxValue=hitCharge->at(il)*m_conversionfactor/IBL_PLANAR_sensorthickness*cos(hot_Alpha);}
	 } else {
	 	dEdxValue=hitCharge->at(il)*m_conversionfactor/Pixel_sensorthickness*cos(hot_Alpha);


	 }
	dEdxModule[thisTuple]->Fill(dEdxValue);
	dEdxModule_rebin[thisTuple]->Fill(dEdxValue);
	 } //loop over hitCharge  // check on cluster quality
	} // loop over layer // end loop on clusters
	
   } // end loop on tracks
   
   h1_nEvents->Fill(nEvents);
   h1_nTracks->Fill(nTr);


 
   //Save the plots
   TString outputfile;
   outputfile.Form("step1.root");
  TFile *myOutFile = TFile::Open(outputfile,"RECREATE");
      myOutFile->mkdir("rebin");
      myOutFile->mkdir("noRebin");
  
    h1_isEndCap->Write(); 
    h1_layer->Write(); 
    h1_etaModule->Write(); 
    h1_phiModule->Write(); 
    h1_nEvents->Write();
    h1_nTracks->Write();
    h1_pt->Write();
    
    int emptyHists = 0;
    int n_differentMaxBins = 0;
    int n_consecMaxBins = 0;
    int n_notConsecMaxBins = 0;
    int n_notConsecMaxBinsFIXED = 0;
    int n_shiftedMaxBinsR = 0;
    int n_shiftedMaxBinsL = 0;
    int n_sameMaxBins = 0;

    for (auto it = dEdxModule.begin(); it!= dEdxModule.end(); it++)  {
	int isEC = std::get<0>(it->first);
	int layer = std::get<1>(it->first);
	int phi = std::get<2>(it->first);
	int eta = std::get<3>(it->first);
      TH1F* H_dEdx = it->second;
      std::tuple thisTuple = make_tuple(isEC,layer,phi,eta);

      entriesModule[thisTuple] = it->second->GetEntries(); 
      //save dEdxModule to file before any rebinning
      myOutFile->cd("noRebin");

//========================= start gaus fit BEFORE REBIN  ==============================================
  //if (type == "gausNoRebin")
  //{
   //     float maxChiSquare = 5;
        float M = 0.7; //left limit of fit range
        float N = 0.7; //right limit of fit range
        int bin1 = H_dEdx->FindFirstBinAbove(H_dEdx->GetMaximum()/2);
        int bin2 = H_dEdx->FindLastBinAbove(H_dEdx->GetMaximum()/2);
        double fwhm = H_dEdx->GetBinCenter(bin2) - H_dEdx->GetBinCenter(bin1);
        float bin_max = H_dEdx->GetBinCenter(H_dEdx->GetMaximumBin()) ;
  //      cout << "Maximum is at " << bin_max << endl ;
  //      cout << "FWHM = " << fwhm << endl;
  
        //Define fit interval
        float bin1_fit = bin_max-M*(fwhm/2) ;
        float bin2_fit = bin_max+N*(fwhm/2) ;
      
        //Define the fit function
        TF1 *fit_fun = new TF1("fit_fun","gaus",bin1_fit,bin2_fit);
        fit_fun->SetLineColor(kRed);
        fit_fun->SetNpx(1000);
  
        //initialize parameters
        fit_fun->SetParameter(1,H_dEdx->GetBinCenter(bin_max)); //initialize MPV to bin center of bin with maximum 
        fit_fun->SetParameter(2,fwhm/2.35); //initialize sigma from fwhm
      
        //Fit the histogram in the specified range
        it->second->Fit("fit_fun","RQ");
        redChiSquareModule[thisTuple] = fit_fun->GetChisquare()/fit_fun->GetNDF(); 
        entriesModule[thisTuple] = it->second->GetEntries(); 
     //   if (redChiSquareModule[thisTuple]<maxChiSquare) {
          MPVModule[thisTuple] = fit_fun->GetParameter(1); 
     //   }
     //   else { // if bad fit, try rebinning
     //     int maxcount=0;
     //     while (redChiSquareModule[thisTuple]>maxChiSquare && maxcount<3) {
     //     	std::cout << "chi square: " << redChiSquareModule[thisTuple] << ", maxcount: " << maxcount << std::endl;
     //       maxcount++;
     //       it->second->Rebin(2);
  
     //       bin1 = it->second->FindFirstBinAbove(it->second->GetMaximum()/2);
     //       bin2 = it->second->FindLastBinAbove(it->second->GetMaximum()/2);
     //       fwhm = it->second->GetBinCenter(bin2) - it->second->GetBinCenter(bin1);
     //       bin_max = it->second->GetBinCenter(it->second->GetMaximumBin()) ;
  // //         cout << "Maximum is at " << bin_max << endl ;
  // //         cout << "FWHM = " << fwhm << endl;
  
     //       //Define fit interval
     //       bin1_fit = bin_max-M*(fwhm/2) ;
     //       bin2_fit = bin_max+N*(fwhm/2) ;
  
     //       //initialize parameters
     //       fit_fun->SetParameter(1,it->second->GetBinCenter(bin_max)); //initialize MPV to bin center of bin with maximum 
     //       fit_fun->SetParameter(2,fwhm); //initialize sigma to fwhm
     //   
     //       //Define the fit function
     //       fit_fun->SetRange(bin1_fit,bin2_fit);
     // 
     //       //Fit the histogram in the specified range
     //       it->second->Fit("fit_fun","RQ");
     //       redChiSquareModule[thisTuple] = fit_fun->GetChisquare()/fit_fun->GetNDF(); 
     //       if (redChiSquareModule[thisTuple]<maxChiSquare) {
     //         MPVModule[thisTuple] = fit_fun->GetParameter(1); 
     //       }
     //     }
     //   }
  
  
         //Print useful info of the fit
  //      std::cout << fit_fun->GetChisquare() << " " << fit_fun->GetNDF() << " " ;
  //      std::cout  << fit_fun->GetChisquare()/fit_fun->GetNDF() << " "  ;
  //      std::cout  << fit_fun->GetParameter(0) << " " << fit_fun->GetParError(0) << " " ;
  //      std::cout  << fit_fun->GetParameter(1) << " " << fit_fun->GetParError(1) << " " ;
  //      std::cout  << fit_fun->GetParameter(2) << " " << fit_fun->GetParError(2) << std::endl ;
  
        
      h1_redChiSquare->Fill(fit_fun->GetChisquare()/fit_fun->GetNDF());
      float MPVerrValue = fit_fun->GetParError(1);
      MPVerrModule[thisTuple] = MPVerrValue; 
    //}
      it->second->Write();
      myOutFile->cd(); //return to top directory


      myOutFile->cd("rebin");


//========================= peak from weighted mean around max =====================
      int max_bin = H_dEdx->GetMaximumBin();


      //check that they are the three binx with highest counts (otherwise, e.g. the binning could be too fine)
      //find bins with 2nd and 3rd maximum
      int max1bin=1;
      int max2bin=1;
      for (int bin=1; bin<=H_dEdx->GetNbinsX(); bin++)
      {
        if (bin==max_bin) continue;
	if (H_dEdx->GetBinContent(bin)>H_dEdx->GetBinContent(max1bin)) {
			max1bin = bin;
			}
      }
      for (int bin=1; bin<=H_dEdx->GetNbinsX(); bin++)
      {
        if (bin==max_bin) continue;
        if (bin==max1bin) continue;
	if (H_dEdx->GetBinContent(bin)>H_dEdx->GetBinContent(max2bin)) {
			max2bin = bin;
			}
      }

      int array[3] = {max1bin, max_bin, max2bin};
      sort(array, array + 3);

      //count how many hists have the 3 mximums consecutive or not, if consecutive count if they are mmM or Mmm (shifted left or right instead of mMm)
      if ( (array[2]-array[0])==2 ) 
      { 
	n_consecMaxBins++;
      }
      if ( (array[2]-array[0])>2 ) 
      { 
	n_notConsecMaxBins++;
        std::cout << "WARNING: 3 bins with highest counts are not consecutive! in " << H_dEdx->GetName() << std::endl;
	std::cout << "Expected: " << max_bin-1 << " " << max_bin << " " << max_bin+1 << std::endl;
	std::cout << "Found: " ;
        printIntArray(array, 3);
      }
      if ( (array[0]==max_bin) && (array[1]==max_bin+1) && (array[2]==max_bin+2) )
      {
        n_shiftedMaxBinsR++;
        std::cout << "WARNING: 3 bins with highest counts SHIFTED RIGHT! in " << H_dEdx->GetName() << std::endl;
	std::cout << "Expected: " << max_bin-1 << " " << max_bin << " " << max_bin+1 << std::endl;
	std::cout << "Found: " ;
        printIntArray(array, 3);
      }
      if ( (array[0]==max_bin-2) && (array[1]==max_bin-1) && (array[2]==max_bin) )
      {
        n_shiftedMaxBinsL++;
        std::cout << "WARNING: 3 bins with highest counts SHIFTED LEFT! in " << H_dEdx->GetName() << std::endl;
	std::cout << "Expected: " << max_bin-1 << " " << max_bin << " " << max_bin+1 << std::endl;
	std::cout << "Found: " ;
        printIntArray(array, 3);
      }
      if ( (array[0]==max_bin-1) && (array[1]==max_bin) && (array[2]==max_bin+1) )
      {
        n_sameMaxBins++;
        std::cout << "OK: 3 bins with highest counts as expected! in " << H_dEdx->GetName() << std::endl;
      }


      //rebin until max bins are consecutive:
      int countRebin=0;
      while ( (array[2]-array[0])>2 )
      {
	if (countRebin>2) break;
        countRebin++;
        H_dEdx->Rebin();
	dEdxModule_rebin[thisTuple]->Rebin();
        //it->second->Rebin();
        max_bin = H_dEdx->GetMaximumBin();
        for (int bin=1; bin<=H_dEdx->GetNbinsX(); bin++)
        {
          if (bin==max_bin) continue;
          if (H_dEdx->GetBinContent(bin)>H_dEdx->GetBinContent(max1bin)) {
          		max1bin = bin;
          		}
        }
        for (int bin=1; bin<=H_dEdx->GetNbinsX(); bin++)
        {
          if (bin==max_bin) continue;
          if (bin==max1bin) continue;
          if (H_dEdx->GetBinContent(bin)>H_dEdx->GetBinContent(max2bin)) {
          		max2bin = bin;
          		}
        }

        array[0]=max1bin;
	array[1]=max_bin;
	array[2]=max2bin;
        sort(array, array + 3);
        if ( (array[2]-array[0])==2 )
        {
  	  n_notConsecMaxBinsFIXED++;
          std::cout << "OK after **REBINNED** " << countRebin << ": 3 bins with highest counts are consecutive! in " << H_dEdx->GetName() << std::endl;
        }
	else
        {
          std::cout << "Rebinning of " << H_dEdx->GetName() << " did not work (bins still not consecutive)" << std::endl;
        }
      } //rebin until max bins are consecutive 

      //========================= start gaus fit ==============================================
  //if (type == "gaus")
   //     float maxChiSquare = 5;
        M = 0.7; //left limit of fit range
        N = 0.7; //right limit of fit range
        bin1 = H_dEdx->FindFirstBinAbove(H_dEdx->GetMaximum()/2);
        bin2 = H_dEdx->FindLastBinAbove(H_dEdx->GetMaximum()/2);
        fwhm = H_dEdx->GetBinCenter(bin2) - H_dEdx->GetBinCenter(bin1);
        bin_max = H_dEdx->GetBinCenter(H_dEdx->GetMaximumBin()) ;
  //      cout << "Maximum is at " << bin_max << endl ;
  //      cout << "FWHM = " << fwhm << endl;
  
        //Define fit interval
        bin1_fit = bin_max-M*(fwhm/2) ;
        bin2_fit = bin_max+N*(fwhm/2) ;
      
        //Define the fit function
        TF1 *fit_fun2 = new TF1("fit_fun2","gaus",bin1_fit,bin2_fit);
        fit_fun2->SetLineColor(kRed);
        fit_fun2->SetNpx(1000);
  
        //initialize parameters
        fit_fun2->SetParameter(1,H_dEdx->GetBinCenter(bin_max)); //initialize MPV to bin center of bin with maximum 
        fit_fun2->SetParameter(2,fwhm/2.35); //initialize sigma from fwhm
      
        //Fit the histogram in the specified range
        H_dEdx->Fit("fit_fun2","RQ");
        redChiSquareModule_rebin[thisTuple] = fit_fun2->GetChisquare()/fit_fun2->GetNDF(); 
        entriesModule_rebin[thisTuple] = H_dEdx->GetEntries(); 
          MPVModule_rebin[thisTuple] = fit_fun2->GetParameter(1); 
  
         //Print useful info of the fit
  //      std::cout << fit_fun2->GetChisquare() << " " << fit_fun2->GetNDF() << " " ;
  //      std::cout  << fit_fun2->GetChisquare()/fit_fun2->GetNDF() << " "  ;
  //      std::cout  << fit_fun2->GetParameter(0) << " " << fit_fun2->GetParError(0) << " " ;
  //      std::cout  << fit_fun2->GetParameter(1) << " " << fit_fun2->GetParError(1) << " " ;
  //      std::cout  << fit_fun2->GetParameter(2) << " " << fit_fun2->GetParError(2) << std::endl ;
  
        
      //h1_redChiSquare->Fill(fit_fun2->GetChisquare()/fit_fun2->GetNDF());
      MPVerrValue = fit_fun2->GetParError(1);
      MPVerrModule_rebin[thisTuple] = MPVerrValue; 

    H_dEdx->Write();
    myOutFile->cd(); //return to top directory

    h1_entries->Fill(it->second->GetEntries());
//========================================== check dEdxModule hists =================================================
    if(it->second->GetEntries()<1) {
      emptyHists++;
      Int_t nx = it->second->GetNbinsX()+1;
      Int_t overflow = it->second->GetBinContent(nx);
      std::cout <<  it->second->GetName() << " is empty. Overflow:" << overflow << std::endl;
      }

/////////////////////////////////////////// check axis bins for MPV &co. plots //////////////////////////////////////////////////////////
	TString plotName; //name of histogram in MPV (et similar) plots, set for a pair (isEC, layer)
	std::tuple thisPair = make_tuple(isEC, layer);
	if (minPhi[thisPair]>phi) minPhi[thisPair]=phi;
	if (minEta[thisPair]>eta) minEta[thisPair]=eta;
	if (maxPhi[thisPair]<phi) maxPhi[thisPair]=phi;
	if (maxEta[thisPair]<eta) maxEta[thisPair]=eta;
/////////////////////////////////////////////////////////////////////////////////////////////////////////////

    }//loop over map dEdxModule

    h1_redChiSquare->Write();
    h1_entries->Write();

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
      TH1F* H_dEdx = it->second;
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
      basedir.Form("folderOutput_step1_TEST/");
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

      myOutFile->cd();

      //std::cout << histMPV->GetName() << "nbinsX, nbinsY: " << histMPV->GetNbinsX() << ", " << histMPV->GetNbinsY() << std::endl;
    }


    //================================= PRINT PHI-ETA MAP OF MODULES TO FILE ==========================================================
    ofstream myfile;//print phi,eta for each module
    myfile.open ("phi-eta_map.txt");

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






    std::cout << "number of dEdxModule hists initialized: " << dEdxModule.size() << std::endl;
    std::cout << "Total empty hists: " << emptyHists << "\n" << std::endl;
    std::cout << "Total different max bins: " << n_differentMaxBins << std::endl;
    std::cout << "n_consecMaxBins: " << n_consecMaxBins << std::endl;
    std::cout << "Total shifted RIGHT bins: " << n_shiftedMaxBinsR << std::endl;
    std::cout << "Total shifted LEFT bins: " << n_shiftedMaxBinsL << std::endl;
    std::cout << "Total SAME max: " << n_sameMaxBins << std::endl;
    std::cout << "Sum shifted right + shifted left + same max" << n_shiftedMaxBinsR+n_shiftedMaxBinsL+n_sameMaxBins << "\n" << std::endl;


    std::cout << "n_notConsecMaxBins: " << n_notConsecMaxBins << std::endl;
    std::cout << "n_notConsecMaxBinsFIXED: " << n_notConsecMaxBinsFIXED << std::endl;

    myOutFile->Close();
    
     //std::cout << "========  " << nTr << " " << nTrSS << " " <<  nTrFewSiHits << std::endl;
} //macro







//int main(){
//    macro();
//    }


