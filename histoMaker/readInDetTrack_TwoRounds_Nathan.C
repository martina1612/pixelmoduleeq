#include "TFile.h"
#include "TH1F.h"
#include "TTreeReader.h"
#include "TTreeReaderValue.h"
#include "TString.h"
#include <vector>


void macro(){
// to compute the dE/dx for layer/modules and get the weighting factors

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

//	TFile *myFile  = TFile::Open("/eos/atlas/atlascerngroupdisk/det-pix/offline/tuples/data/data23_900GeV/trktree-data23_900GeV.00460009.physics_MinBias.daq.RAW._lb019X.f1316.DAOD_IDTRKVALID.root");
TFile *myFile  = TFile::Open("/eos/atlas/atlascerngroupdisk/det-pix/offline/tuples/data/data23_13p6TeV/trktree-data23_13p6TeV.00452241.physics_Main.daq.RAW.f1316.DAOD_IDTRKVALID.root");


	TTreeReader myReader("trktree", myFile);
	TTreeReaderValue<float> trackPt(myReader, "trackPt");
	TTreeReaderValue<float> trackEta(myReader, "trackEta");
	TTreeReaderValue<float> trackTheta(myReader, "trackTheta");
	TTreeReaderValue<float> trackdEdx(myReader, "trackPixeldEdx");
	TTreeReaderValue<int>  trackNPixelHits(myReader, "trackNPixelHits");
 	TTreeReaderValue<int> trackNPixelHoles(myReader, "trackNPixelHoles");
  	TTreeReaderValue<int> trackNPixelLayers(myReader, "trackNPixelLayers");
        TTreeReaderValue<int> trackNPixelOutliers(myReader, "trackNPixelOutliers");
        TTreeReaderValue<int> trackNIBLHits(myReader, "trackNIBLHits");
	TTreeReaderValue<int> trackNPixeldEdx(myReader, "trackNPixeldEdx");
    
   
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
	
	
   // Instance of the graph
   TH2F *h2= new TH2F("h2","h2",11,-0.5,10.5,11,-0.5,10.5);
   TH1F *hpT = new TH1F("hpT","hpT",100, 0, 50);
   TH1F *heta = new TH1F("heta","heta",60, -3, 3);
   hpT->SetTitle("pT;pT [GeV];Arb.Units");
   TH1F *hToTIBL = new TH1F("hToTIBL","hToTIBL",21, -0.5, 20.5);
   TH1F *hChIBL = new TH1F("hChIBL","hChIBL",100, 0, 100000);
   TH1F *hChL0 = new TH1F("hChL0","hChL0",100, 0, 100000);
   TH1F *hChL1 = new TH1F("hChL1","hChL1",100, 0, 100000);
   TH1F *hChL2 = new TH1F("hChL2","hChL2",100, 0, 100000);
   TH1F *hdEdx = new TH1F("hdEdx","hdEdx",100, 0, 5);
   TH1F *hdEdxIBL = new TH1F("hdEdxIBL","hdEdxIBL",100, 0, 5);
   TH1F *hdEdxL0 = new TH1F("hdEdxL0","hdEdxL0",100, 0, 5);
   TH1F *hdEdxL1 = new TH1F("hdEdxL1","hdEdxL1",100, 0, 5);
   TH1F *hdEdxL2 = new TH1F("hdEdxL2","hdEdxL2",100, 0, 5);
   TH1F *hdEdxEC0 = new TH1F("hdEdxEC0","hdEdxEC0",100, 0, 5);
   TH1F *hdEdxEC1 = new TH1F("hdEdxEC1","hdEdxEC1",100, 0, 5);
   TH1F *hdEdxEC2 = new TH1F("hdEdxEC2","hdEdxEC2",100, 0, 5);
      TH1F *hdEdxL0_C = new TH1F("hdEdxL0_C","hdEdxL0_C",100, 0, 5);
      TH1F *hdEdxL0_E = new TH1F("hdEdxL0_E","hdEdxL0_E",100, 0, 5);


//by vector<int> hitLayer (==0 IBL, 1 BL, 2, L1 and 3 L2) and vector<int> hitIsEndCap (==0 for barrel).

   int nTr = 0;
   float hot_Alpha, dEdxValue;
   while (myReader.Next()&&nTr<1000000000) {
  //loop on tracks
	nTr= nTr+1; 
	if(nTr%100000 == 0)std::cout << nTr << std::endl;
	heta->Fill(*trackEta);
	hpT->Fill(*trackPt);
	hdEdx->Fill(*trackdEdx);
	h2->Fill(*trackNPixelHits,*trackNPixeldEdx); 

//	std::cout << "========  " << nTr << " " <<  *trackPt << " "  <<  *trackEta << " " << *trackNPixelHits << " " << hitLayer->size()<< "  ======== " << std::endl;
					
	for(Int_t il = 0; il < hitLayer->size() ; il++){
        //loop on pixel hits in track
	//std::cout << il << " " <<    hitLayer->at(il) << " " << hitIsIBL->at(il) << " " << hitIsEndCap->at(il) << " " << hitCharge->at(il) << " "  << std::endl;
		hot_Alpha=atan(sqrt(tan(trkPhiOnSurface->at(il))*tan(trkPhiOnSurface->at(il))+tan(trkThetaOnSurface->at(il))*tan(trkThetaOnSurface->at(il))));	
	// check IBL information is redundant
	// if(hitLayer->at(il)==0&&hitIsIBL->at(il)!=1&&abs(hitIsEndCap->at(il))!=2)std::cout<< "??? " << std::endl;
	 if(hitIsIBL->at(il)){
	 	if (hitIs3D->at(il)){dEdxValue=hitCharge->at(il)*m_conversionfactor/IBL_3D_sensorthickness*cos(hot_Alpha);}
		else {dEdxValue=hitCharge->at(il)*m_conversionfactor/IBL_PLANAR_sensorthickness*cos(hot_Alpha);}
 		hChIBL->Fill(hitCharge->at(il)*cos(hot_Alpha));
 		hdEdxIBL->Fill(dEdxValue);
		hToTIBL->Fill(hitToT->at(il));
	} else {
	 	dEdxValue=hitCharge->at(il)*m_conversionfactor/Pixel_sensorthickness*cos(hot_Alpha);
	 	if(hitLayer->at(il)==1&&hitIsEndCap->at(il)==0){
	 		hChL0->Fill(hitCharge->at(il)*cos(hot_Alpha));
			hdEdxL0->Fill(dEdxValue);
			//std::cout<< hitEtaModule->at(il) << std::endl;
			if(hitEtaModule->at(il)==0)hdEdxL0_C->Fill(dEdxValue);
			if(fabs(hitEtaModule->at(il))==6)hdEdxL0_E->Fill(dEdxValue);
		}
		 if(hitLayer->at(il)==2&&hitIsEndCap->at(il)==0){
		 	hChL1->Fill(hitCharge->at(il)*cos(hot_Alpha));
			hdEdxL1->Fill(dEdxValue);
		}
		 if(hitLayer->at(il)==3&&hitIsEndCap->at(il)==0){
		 	hChL2->Fill(hitCharge->at(il)*cos(hot_Alpha));
			hdEdxL2->Fill(dEdxValue);
		}
		if(hitLayer->at(il)==0&&hitIsEndCap->at(il)!=0)hdEdxEC0->Fill(dEdxValue);
		if(hitLayer->at(il)==1&&hitIsEndCap->at(il)!=0)hdEdxEC1->Fill(dEdxValue);
		if(hitLayer->at(il)==2&&hitIsEndCap->at(il)!=0)hdEdxEC2->Fill(dEdxValue);
	}
  	} // end loop on clusters
   } // end loop on tracks
 

    // Make the plot estetically better
    hdEdxIBL->SetLineColor(kBlue);
    hdEdxL0->SetLineColor(kBlue+1);
    hdEdxL1->SetLineColor(kBlue+2);
    hdEdxL2->SetLineColor(kBlue+3);
 /*
    // The canvas on which we'll draw the graph
    auto  mycanvas = new TCanvas();
    mycanvas->Divide(2,2);
    mycanvas->cd(1);
    hdEdxIBL->Draw();
    mycanvas->cd(2);
    hdEdxL0->Draw();
    mycanvas->cd(3);
    hdEdxL1->Draw();
    mycanvas->cd(4);
    hdEdxL2->Draw();
    hdEdx->Draw();
    */

    // Draw the graph !
  //  graph.DrawClone("APE");
 //  mycanvas->Print("graph_with_law.pdf");
 
 
   //Save the plots
 //  TFile *myOutFile = TFile::Open("OutPuts_test.root","RECREATE");
  TFile *myOutFile = TFile::Open("OutPuts_13p6TeV.root","RECREATE");
    hdEdxIBL->Write();
    hdEdxL0->Write();
    hdEdxL1->Write();
    hdEdxL2->Write();
    hdEdxEC0->Write();
    hdEdxEC1->Write();
    hdEdxEC2->Write();    
    hChIBL->Write();
    hChL0->Write();
    hChL1->Write();
    hChL2->Write();
    heta->Write();
    hpT->Write();
    h2->Write();
    hdEdx->Write();
    hdEdxL0_E->Write();
    hdEdxL0_C->Write();
    myOutFile->Close();
}


//  =======================================================================================================
//  =======================================================================================================

void macro_dEdx(){
// To conpare the new dE/dx definitions, given the weighting factors computed above

  float energyPair = 3.68e-6; //! 
  float sidensity = 2.329; //!
  float m_conversionfactor=energyPair/(sidensity); //!
  float Pixel_sensorthickness=.025; //! 
  float IBL_3D_sensorthickness=.023; //! 
  float IBL_PLANAR_sensorthickness=.020; //!
  
  //float ChargeBWeight[] = {1, 1, 1, 1};
  //float ChargeEWeight[] = {1,1,1};
  float ChargeBWeight[] = {1.00/0.67, 1.00/0.85, 1.00/0.96, 1.00};
  float ChargeEWeight[] = {1.00/1.05,1.00/1.07,1.00/1.08};
  //float ChargeBWeight[] = {1, 1, 1, 1};
  float Weight;

	TString filename;

//	TFile *myFile  = TFile::Open("/eos/atlas/atlascerngroupdisk/det-pix/offline/tuples/data/data23_900GeV/trktree-data23_900GeV.00460009.physics_MinBias.daq.RAW._lb019X.f1316.DAOD_IDTRKVALID.root");
TFile *myFile  = TFile::Open("/eos/atlas/atlascerngroupdisk/det-pix/offline/tuples/data/data23_13p6TeV/trktree-data23_13p6TeV.00452241.physics_Main.daq.RAW.f1316.DAOD_IDTRKVALID.root");

	TTreeReader myReader("trktree", myFile);
	TTreeReaderValue<float> trackPt(myReader, "trackPt");
	TTreeReaderValue<float> trackEta(myReader, "trackEta");
	TTreeReaderValue<float> trackTheta(myReader, "trackTheta");
	TTreeReaderValue<float> trackdEdx(myReader, "trackPixeldEdx");
	TTreeReaderValue<int>  trackNPixelHits(myReader, "trackNPixelHits");
 	TTreeReaderValue<int> trackNPixelHoles(myReader, "trackNPixelHoles");
  	TTreeReaderValue<int> trackNPixelLayers(myReader, "trackNPixelLayers");
        TTreeReaderValue<int> trackNPixelOutliers(myReader, "trackNPixelOutliers");
        TTreeReaderValue<int> trackNIBLHits(myReader, "trackNIBLHits");
	TTreeReaderValue<int> trackNPixeldEdx(myReader, "trackNPixeldEdx");
    
   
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

	
	
   // Instance of the graph
   TH2F *h2_clusters= new TH2F("h2_clusters","h2_clusters",11,-0.5,10.5,11,-0.5,10.5);     h2_clusters->SetTitle("hits;nHits;ndEdxHits"); 
   TH2F *h2_myclusters= new TH2F("h2_myclusters","h2_myclusters",11,-0.5,10.5,11,-0.5,10.5); h2_myclusters->SetTitle("myhits;mynHits;ndEdxHits"); 
   TH2F *h2_mydEdx= new TH2F("h2_mydEdx","h2_mydEdx",50,0,2,50,0,2); h2_mydEdx->SetTitle("dEdx is same good hits;mydEdx;dEdx");
   
   
   TH2F *h2_myRMSvsdEdx = new TH2F("h2_myRMSvsdEdx","h2_myRMSvsdEdx",50,0, 2,50, 0,1);
   TH2F *h2_myRMSvsdEdx_weighted = new TH2F("h2_myRMSvsdEdx_weighted","h2_myRMSvsdEdx_weighted", 50,0, 2,50, 0,1);
   TH2F *h2_RMSvsdEdx = new TH2F("h2_RMSvsdEdx","h2_RMSvsdEdx",50,0, 2,50, 0,1);
   
   TH1F *h1diff_mydEdx = new TH1F("h1diff_mydEdx","h1diff_mydEdx",100, -2, 2);


   TH1F *hpT = new TH1F("hpT","hpT",100, 0, 50);
   TH1F *heta = new TH1F("heta","heta",60, -3, 3);
   hpT->SetTitle("pT;pT [GeV];Arb.Units");   
   TH1F *hdEdx = new TH1F("hdEdx","hdEdxIBL",100, 0, 5);
   TH1F *hmydEdx = new TH1F("hmydEdx","hdEdxL0",100, 0, 5);
   TH1F *hmydEdx_weighted = new TH1F("hmydEdx_weighted","hmydEdx_weighted",100, 0, 5);
   TH1F *hmyRMSdEdx = new TH1F("hmyRMSdEdx","hmyRMSdEdx",100, 0, 1);
   TH1F *hmyRMSdEdx_weighted = new TH1F("hmyRMSdEdx_weighted","hmyRMSdEdx_weighted",100, 0, 1);
   TH1F *hdEdxIBL = new TH1F("hdEdxIBL","hdEdxIBL",100, 0, 5);
   TH1F *hdEdxL0 = new TH1F("hdEdxL0","hdEdxL0",100, 0, 5);
   TH1F *hdEdxIBL_weighted = new TH1F("hdEdxIBL_weighted","hdEdxIBL_weighted",100, 0, 5);
   TH1F *hdEdxL0_weighted = new TH1F("hdEdxL0_weighted","hdEdxL0_weighted",100, 0, 5);


   float debug = false;
   float debugL = false;

   float mytrackdEdx, mytrackdEdx_weighted, myRMStrackdEdx, myRMStrackdEdx_weighted;	
   std::vector<float> clusterdEdx, clusterdEdx_weighted;
   int mynpixelhits; 
   int nTr = 0;
   float hot_Alpha, dEdxValue;
   int nCluster0Charge;
   float temp_Sum1, temp_Sum2;
   // counters on discharged by vector<int> hitRemovedLayer (==0 IBL, 1 BL, 2, L1 and 3 L2) and vector<int> hitIsEndCap (==0 for barrel).
   
   
   while (myReader.Next()&&nTr<100000000) {
  //loop on tracks
        nCluster0Charge=0;
  	mynpixelhits = 0;
 	mytrackdEdx = 0;
 	mytrackdEdx_weighted = 0;
	myRMStrackdEdx = 0;
	myRMStrackdEdx_weighted = 0;
	temp_Sum1 = 0;
	temp_Sum2 = 0;
	
	
	clusterdEdx.clear();
	clusterdEdx_weighted.clear();
	
	nTr= nTr+1; 
	if(nTr%100000 == 0)std::cout << nTr << std::endl;
	if(debugL)std::cout << "========  " << nTr << " " <<  *trackPt << " "  <<  *trackEta << " " << *trackNPixelHits << " " << hitLayer->size()<< "  ======== " << std::endl;
					
	for(Int_t il = 0; il < hitLayer->size() ; il++){
        //loop on pixel hits in track and get the dedx per clusters on track

	
	// Compute  weighting factors according to endcap/barrel and layer
	if(hitIsEndCap->at(il)==0 && hitLayer->at(il)==0) Weight = ChargeBWeight[0];
	if(hitIsEndCap->at(il)==0 && hitLayer->at(il)==1) Weight = ChargeBWeight[1];
	if(hitIsEndCap->at(il)==0 && hitLayer->at(il)==2) Weight = ChargeBWeight[2];
	if(hitIsEndCap->at(il)==0 && hitLayer->at(il)==3) Weight = ChargeBWeight[3];
	if(hitIsEndCap->at(il)==1 && hitLayer->at(il)==1) Weight = ChargeEWeight[0];
	if(hitIsEndCap->at(il)==1 && hitLayer->at(il)==2) Weight = ChargeEWeight[1];
	if(hitIsEndCap->at(il)==1 && hitLayer->at(il)==3) Weight = ChargeEWeight[2];

	
      hot_Alpha=atan(sqrt(tan(trkPhiOnSurface->at(il))*tan(trkPhiOnSurface->at(il))+tan(trkThetaOnSurface->at(il))*tan(trkThetaOnSurface->at(il))));	
	// check IBL information is redundant
	// if(hitLayer->at(il)==0&&hitIsIBL->at(il)!=1&&abs(hitIsEndCap->at(il))!=2)std::cout<< "??? " << std::endl;

////////////////
// BLOCK #0 
// Compute Cluster dEdx standard and with weights
///////////////

	 if(hitIsIBL->at(il)){
	 	if (hitIs3D->at(il)){dEdxValue=hitCharge->at(il)*m_conversionfactor/IBL_3D_sensorthickness*cos(hot_Alpha);}
		else {dEdxValue=hitCharge->at(il)*m_conversionfactor/IBL_PLANAR_sensorthickness*cos(hot_Alpha);}
		// clusterdEdx[npixelhits]=dEdxValue;
		hdEdxIBL->Fill(dEdxValue);
		hdEdxIBL_weighted->Fill(Weight*dEdxValue);
		clusterdEdx.push_back(dEdxValue);
		clusterdEdx_weighted.push_back(Weight*dEdxValue);
	} else {	
	 	dEdxValue=hitCharge->at(il)*m_conversionfactor/Pixel_sensorthickness*cos(hot_Alpha);	
		if(hitLayer->at(il)==1&&hitIsEndCap->at(il)==0){
			hdEdxL0->Fill(dEdxValue);
			hdEdxL0_weighted->Fill(Weight*dEdxValue);	
			}
		clusterdEdx.push_back(dEdxValue);
		clusterdEdx_weighted.push_back(Weight*dEdxValue);
	}
	if(debug)std::cout  <<    hitLayer->at(il) << " " << hitIsIBL->at(il) << " " << hitIsEndCap->at(il) << " " << hitCharge->at(il) << " F " << clusterdEdx[il] <<std::endl;
	if(clusterdEdx[il] == 0) nCluster0Charge=nCluster0Charge+1;	    

  	}// end loop on clusters
	
	
////////////////
// BLOCK #1 
// Compute Track dEdx standard and with weights (define nUsedhits, sort the cluster charge and truncated average)
////////////////
	
	if(nCluster0Charge==0){
	//Compute the new dE/dx
	
	if(debug)std::cout << "====  " << clusterdEdx.size() << " " << clusterdEdx_weighted.size() << std::endl;
	if(debugL)for(Int_t il = 0; il < hitLayer->size() ; il++){std::cout << "A " << clusterdEdx[il] << " " << clusterdEdx_weighted[il] <<std::endl;}	
	
	// Compute the number of used hits
	if (clusterdEdx.size()>1 && clusterdEdx.size()<5) {mynpixelhits = clusterdEdx.size() - 1;
	} else if (clusterdEdx.size()>4) {mynpixelhits = clusterdEdx.size() - 2;
	} else {mynpixelhits=clusterdEdx.size();}
	
	// Sorth the cluster charge vectors
	std::sort(clusterdEdx.begin(),clusterdEdx.end());
	std::sort(clusterdEdx_weighted.begin(),clusterdEdx_weighted.end());

		
	for(Int_t il = 0; il < mynpixelhits; il++){
		mytrackdEdx += clusterdEdx[il];
		mytrackdEdx_weighted += clusterdEdx_weighted[il];
		}
	mytrackdEdx= mytrackdEdx/mynpixelhits;
	mytrackdEdx_weighted= mytrackdEdx_weighted/mynpixelhits;
	if(debug)std::cout << "====  " << mytrackdEdx << " " << mytrackdEdx_weighted << std::endl;

////////////////
// BLOCK #2 
// Compute RMS of Track dEdx standard and with weights
////////////////
	
	temp_Sum1=0; temp_Sum2=0;
	for(Int_t il = 0; il < mynpixelhits; il++){	
	  temp_Sum1 += (clusterdEdx[il]-mytrackdEdx)*(clusterdEdx[il]-mytrackdEdx);
	  temp_Sum2 += (clusterdEdx_weighted[il]-mytrackdEdx_weighted)*(clusterdEdx_weighted[il]-mytrackdEdx_weighted);
	}
	myRMStrackdEdx= sqrt(temp_Sum1/mynpixelhits)/mytrackdEdx;
	myRMStrackdEdx_weighted= sqrt(temp_Sum2/mynpixelhits)/mytrackdEdx_weighted;
	if(debugL)std::cout << "====  " << mytrackdEdx << " " << myRMStrackdEdx << " " << mytrackdEdx_weighted << " " << myRMStrackdEdx_weighted << std::endl;

			
	
	  // Compare with before 
// std::cout << "My def: " << mynpixelhits << std::endl;
// std::cout<< "My def: " << mynpixelhits << " right definition: " << trackNPixeldEdx << std::endl;//
	if(debug)std::cout   << clusterdEdx.size() << " " <<  mynpixelhits  << " " << mytrackdEdx << std::endl;
	if(debugL)std::cout   << clusterdEdx.size() << " " <<  mynpixelhits  << " " << mytrackdEdx << " == Before " << *trackNPixeldEdx << " " << *trackdEdx << std::endl;
	h2_clusters->Fill(*trackNPixelHits,*trackNPixeldEdx); 
	h2_myclusters->Fill(mynpixelhits,*trackNPixeldEdx); 

	if(mynpixelhits== *trackNPixeldEdx && fabs((mytrackdEdx - *trackdEdx)/(*trackdEdx))<0.1&&mynpixelhits>1) {
		h2_mydEdx->Fill(mytrackdEdx,*trackdEdx); 
		h1diff_mydEdx->Fill((mytrackdEdx - *trackdEdx)/(*trackdEdx)); 
		hmydEdx->Fill(mytrackdEdx); 
		hmydEdx_weighted->Fill(mytrackdEdx_weighted); 
		hmyRMSdEdx->Fill(myRMStrackdEdx); 
		hmyRMSdEdx_weighted->Fill(myRMStrackdEdx_weighted); 
		h2_myRMSvsdEdx->Fill(mytrackdEdx,myRMStrackdEdx); 
		h2_myRMSvsdEdx_weighted->Fill(mytrackdEdx_weighted,myRMStrackdEdx_weighted); 
		h2_RMSvsdEdx->Fill(*trackdEdx,myRMStrackdEdx); 
	
	}	
	}
	
   }  // end loop on tracks 
 
 
   //Save the plots
   TFile *myOutFile = TFile::Open("OutPuts_dEdx_13p6TeV_EOL.root","RECREATE");
//    hdEdxIBL->Write();
h2_clusters->Write(); 
h2_myclusters->Write(); 
h2_mydEdx->Write();
h1diff_mydEdx->Write();
hdEdxIBL->Write();
hdEdxL0->Write();
hdEdxIBL_weighted->Write();
hdEdxL0_weighted->Write();
hmydEdx->Write();
hmydEdx_weighted->Write();
hmyRMSdEdx->Write();
hmyRMSdEdx_weighted->Write();

h2_myRMSvsdEdx->Write(); 
h2_myRMSvsdEdx_weighted->Write(); 
h2_RMSvsdEdx->Write();
 
    myOutFile->Close();   
 
}

int main(){
    macro();
    }

