#include <TH1F.h>
#include <TF1.h>
#include "fitClass.h"
#include <string>

void histoFit(TH1F* H_dEdx, TF1* fitFun, std::string funType, double& mpv, double& rms, int minEntries, double& chi2R){
  
  if(H_dEdx->GetEntries()>minEntries){

    float fitLeftMargin, fitRightMargin;

    if(funType=="landau"){
      float fitLeftMargin = 0.8;
      float fitRightMargin = 1.5;
    } else if (funType=="gaus") {
      float fitLeftMargin = 1.2;
      float fitRightMargin = 0.7;
    }

    // Request that the dEdx distribution is "smooth", otherwise rebin until it looks "smooth"
    // "Smooth" = always decreasing in the first four bin after the maximum
    // "Smooth" = always increasing in the first four bin before the maximum

    int n_bin_after = 8 ;
    int n_bin_before = 6 ;

    int max_Nrebin = 15;
    int rebinCount = 0; 
    
    // Looking at the right side of the peak
    for(int b=0; b<=n_bin_after; b++){
      
      int bin_max = H_dEdx->GetMaximumBin();
      int bin_val = H_dEdx->GetBinContent(bin_max+b);
      // Next bin
      int bin_after_val = H_dEdx->GetBinContent(bin_max+b+1);
      
      if(bin_after_val > bin_val && rebinCount < max_Nrebin){
	H_dEdx->Rebin();
	rebinCount++;
	b=0;
	n_bin_after = n_bin_after/2; 
      }
    }

    // Looking at the left side of the peak
    for(int b=0; b<=n_bin_before; b++){      
      int bin_max = H_dEdx->GetMaximumBin();
      // You need to check that the peak is not at the edge of the TH1D
      if(bin_max-b > 0){
	int bin_val = H_dEdx->GetBinContent(bin_max-b);
	// Previous bin
	int bin_before_val = H_dEdx->GetBinContent(bin_max-b-1);

	if(bin_before_val > bin_val && rebinCount < max_Nrebin){
	  H_dEdx->Rebin();
	  rebinCount++;
	  b=0;
	  n_bin_before = n_bin_before/2; 
	}
      }
    }

    // Define fit range
    
    int binL_fwhm = H_dEdx->FindFirstBinAbove(H_dEdx->GetMaximum()/2);
    int binR_fwhm = H_dEdx->FindLastBinAbove(H_dEdx->GetMaximum()/2);
    int bin_max = H_dEdx->GetMaximumBin();
    
    double fwhm = H_dEdx->GetBinCenter(binR_fwhm) - H_dEdx->GetBinCenter(binL_fwhm);
    float bin_max_center = H_dEdx->GetBinCenter(bin_max) ;
    
    // Define fit interval
    float binL_fit = H_dEdx->FindBin(bin_max_center-fitLeftMargin*(fwhm/2)) ;
    float binR_fit = H_dEdx->FindBin(bin_max_center+fitRightMargin*(fwhm/2)) ;

    float binL_fit_leftEdge = H_dEdx->GetBinCenter(binL_fit)-(H_dEdx->GetBinWidth(binL_fit)/2.0) ;
    float binR_fit_rightEdge = H_dEdx->GetBinCenter(binR_fit)+(H_dEdx->GetBinWidth(binR_fit)/2.0) ;
    
    //Declare fit function range
    fitFun->SetRange(binL_fit_leftEdge,binR_fit_rightEdge);
      
    // Initialize parameters
    // Initialize MPV to bin center of bin with maximum 
    fitFun->SetParameter(1,H_dEdx->GetBinCenter(bin_max_center));
    // Initialize sigma from fwhm
    //fitFun->SetParameter(2,fwhm/2.35);
    
    // Fit the histogram in the specified range
    H_dEdx->Fit(fitFun,"RQ");

    double ndf = fitFun->GetNDF();
    
    if(ndf!=0){

      if(funType=="landau"){
	mpv = fitFun->GetParameter(1) - 0.22278; // See Root:TMath:Landau
      } else if (funType=="gaus"){
	mpv = fitFun->GetParameter(1);
      }				     
      double chi2 = fitFun->GetChisquare();
      chi2R = chi2/ndf;
      rms = fitFun->GetParameter(2); // Getting function rms (Parameter [2] is rms for both landau and gaus functions
    }

    
    else {
      // Increase fit range of +bin (right) and -bin (left) if ndf = 0
      int bin = 1 ; 
    
      while (ndf==0) {
	int bin_max = H_dEdx->GetMaximumBin();
	float binL_fit_ext = H_dEdx->FindBin(bin_max_center-fitLeftMargin*(fwhm/2))-bin ;
	float binR_fit_ext = H_dEdx->FindBin(bin_max_center+fitRightMargin*(fwhm/2))+bin ;
	
	float binL_fit_leftEdge_ext = H_dEdx->GetBinCenter(binL_fit_ext)-(H_dEdx->GetBinWidth(binL_fit)/2.0) ;
	float binR_fit_rightEdge_ext = H_dEdx->GetBinCenter(binR_fit_ext)+(H_dEdx->GetBinWidth(binR_fit)/2.0) ;

	fitFun->SetRange(binL_fit_leftEdge_ext,binR_fit_rightEdge_ext);

	fitFun->SetParameter(1,H_dEdx->GetBinCenter(bin_max_center));
	// Initialize sigma from fwhm
	//fitFun->SetParameter(2,fwhm/2.35);
    
	// Fit the histogram in the specified range
	H_dEdx->Fit(fitFun,"RQ");

	if(funType=="landau"){
	  mpv = fitFun->GetParameter(1) - 0.22278; // See Root:TMath:Landau
	} else if (funType=="gaus"){
	  mpv = fitFun->GetParameter(1);
	}	

	double chi2 = fitFun->GetChisquare();
	ndf = fitFun->GetNDF();
	chi2R = chi2/ndf;
	rms = fitFun->GetParameter(2); // Getting function rms (Parameter [2] is rms for both landau and gaus functions 
	//std::cout << " Attento " << H_dEdx->GetBinContent(bin) << std::endl; 
	  
	// Protection against empty bin
	if(H_dEdx->GetBinContent(binR_fit_ext)>0){
	  bin = bin + 1; // Increase again the bin range if ndf still = 0
	} else {
	   break;
	}
	
      }
    }
    
    
    //Return mpv = -1 & chi2R = -1 if the dEdx histogram has not been fitted due to very low number of entries
  } else {
    mpv = -1;
    chi2R = -1; 
    rms = -1; 
  }
  
}
