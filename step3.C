
#include "TFile.h"
#include "TH1F.h"
#include "TTreeReader.h"
#include "TTreeReaderValue.h"
#include "TString.h"
#include <vector>
#include <iostream>
#include <fstream>

int ENTRIES_CUT = 1000;
float REDCHI_MAX_CUT = 20;
float REDCHI_MIN_CUT = 0.1;

std::vector<std::string> names;
std::map<std::tuple<int,int,int,int>,TH1F*> dEdxModule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
std::map<std::tuple<int,int,int,int>,TH1F*> dEdxModule_rebin; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
std::map<std::tuple<int,int,int,int>,float> MPVmodule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
std::map<std::tuple<int,int,int,int>,float> RMSmodule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
std::map<std::tuple<int,int,int,int>,float> entModule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
std::map<std::tuple<int,int,int,int>,float> redchiModule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]

std::map<std::tuple<int,int>,int> minPhi; //minPhi[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,int> maxPhi; //maxPhi[IsEndcap][hitLayer]
std::map<std::tuple<int,int,int>,int> minEta; //minEta[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int,int>,int> maxEta; //maxEta[IsEndcap][hitLayer][phi]

std::map<std::tuple<int,int,int>,float> phiToAngle; //phiToAngle[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int>,std::vector<int>> phiVector; //phiVector[IsEndcap][hitLayer]

std::map<std::tuple<int,int>,TH2F*> MPV; //MPV[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,TH2F*> MPVerr; //MPVerr[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,TH2I*> entries; //MPV[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,TH2F*> redChiSquare; //MPV[IsEndcap][hitLayer]

std::map<std::tuple<int,int>,TH2F*> MPV_rebin; //MPV[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,TH2F*> MPVerr_rebin; //MPVerr[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,TH2I*> entries_rebin; //MPV[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,TH2F*> redChiSquare_rebin; //MPVerr[IsEndcap][hitLayer]

//for plots MPV vs module eta
std::map<std::tuple<int,int,int>,std::vector<float>> x; //x[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int,int>,std::vector<float>> y; //y[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int,int>,std::vector<float>> ex; //x[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int,int>,std::vector<float>> ey; //y[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int,int>,std::vector<int>> redchi; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> ent; //y[IsEndcap][hitLayer][eta]

std::map<std::tuple<int,int,int>,std::vector<float>> x_rebin; //x[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int,int>,std::vector<float>> y_rebin; //y[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int,int>,std::vector<float>> ex_rebin; //x[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int,int>,std::vector<float>> ey_rebin; //y[IsEndcap][hitLayer][phi]
std::map<std::tuple<int,int,int>,std::vector<int>> redchi_rebin; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> ent_rebin; //y[IsEndcap][hitLayer][eta]

//for plots MPV vs module phi
std::map<std::tuple<int,int,int>,std::vector<float>> xx; //x[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> yy; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> exx; //x[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> eyy; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<int>> redchi2; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> ent2; //y[IsEndcap][hitLayer][eta]

std::map<std::tuple<int,int,int>,std::vector<float>> xx_rebin; //x[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> yy_rebin; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> exx_rebin; //x[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> eyy_rebin; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<int>> redchi2_rebin; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> ent2_rebin; //y[IsEndcap][hitLayer][eta]

std::map<std::tuple<int,int,int>,std::vector<float>> xx_cut; //x[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> yy_cut; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> exx_cut; //x[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> eyy_cut; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<int>> redchi2_cut; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> ent2_cut; //y[IsEndcap][hitLayer][eta]

std::map<std::tuple<int,int,int>,std::vector<float>> xx_rebin_cut; //x[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> yy_rebin_cut; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> exx_rebin_cut; //x[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> eyy_rebin_cut; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<int>> redchi2_rebin_cut; //y[IsEndcap][hitLayer][eta]
std::map<std::tuple<int,int,int>,std::vector<float>> ent2_rebin_cut; //y[IsEndcap][hitLayer][eta]


std::map<std::tuple<int,int>,std::vector<float>> stdev;
std::map<std::tuple<int,int>,std::vector<float>> stdev_rebin;
std::map<std::tuple<int,int>,std::vector<float>> stdev_cut;
std::map<std::tuple<int,int>,std::vector<float>> stdev_rebin_cut;
std::map<std::tuple<int,int>,std::vector<float>> stdev_x;

std::map<std::tuple<int,int,int>,float>newMPVerror; //x[IsEndcap][hitLayer][eta] //stdDev of (MPVodd - MPVeven) distribution
std::map<std::tuple<int,int,int>,float>oldMPVerror; //x[IsEndcap][hitLayer][eta] //average of errors at same eta module distribution


std::map<std::tuple<int,int,int>,TCanvas*> c_MPVSameEta; //dEdxModule[IsEndcap][hitLayer][moduleEta]
std::map<std::tuple<int,int,int>,TH1F*> MPVSameEta; //dEdxModule[IsEndcap][hitLayer][moduleEta]
std::map<std::tuple<int,int,int>,float> RMS_MPVSameEta; //dEdxModule[IsEndcap][hitLayer][moduleEta]
std::map<std::tuple<int,int,int>,float> mean_MPVSameEta; //dEdxModule[IsEndcap][hitLayer][moduleEta]

std::map<std::tuple<int,int,int>,TCanvas*> c_RMSSameEta; //dEdxModule[IsEndcap][hitLayer][moduleEta]
std::map<std::tuple<int,int,int>,TH1F*> RMSSameEta; //dEdxModule[IsEndcap][hitLayer][moduleEta]
std::map<std::tuple<int,int,int>,float> RMS_RMSSameEta; //dEdxModule[IsEndcap][hitLayer][moduleEta]
std::map<std::tuple<int,int,int>,float> mean_RMSSameEta; //dEdxModule[IsEndcap][hitLayer][moduleEta]

std::map<std::tuple<int,int,int>,TCanvas*> c_MPVvsRMS; //dEdxModule[IsEndcap][hitLayer][moduleEta]
std::map<std::tuple<int,int,int>,TH2F*> MPVvsRMS; //dEdxModule[IsEndcap][hitLayer][moduleEta]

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



    //fill min/max of phi/eta
	if(minPhi.find(thisPair)==minPhi.end()) {
   	   minPhi[thisPair] = 0;
   	   maxPhi[thisPair] = 0;
	}
	if (minPhi[thisPair]>phi) minPhi[thisPair]=phi;
	if (maxPhi[thisPair]<phi) maxPhi[thisPair]=phi;
	if(minEta.find(thisTriplet)==minEta.end()) {
   	   minEta[thisTriplet] = 0;
   	   maxEta[thisTriplet] = 0;
	}
	if (minEta[thisTriplet]>eta) minEta[thisTriplet]=eta;
	if (maxEta[thisTriplet]<eta) maxEta[thisTriplet]=eta;


    //fill MPV and MPVerr
    if(MPV.find(thisPair)==MPV.end()) {
      TString basename;
      formTitle(basename, isEC, layer);
      TString MPVname, MPVerrname;
      MPVname.Form("MPV_%s", basename.Data());
      MPVerrname.Form("MPVerr_%s", basename.Data());
      MPVname.ReplaceAll("-","m");
      MPVerrname.ReplaceAll("-","m");
      
      MPV[thisPair] = (TH2F*)f->Get(MPVname);
      MPVerr[thisPair] = (TH2F*)f->Get(MPVerrname);
      MPV_rebin[thisPair] = (TH2F*)f->Get(MPVname+"_rebin");
      MPVerr_rebin[thisPair] = (TH2F*)f->Get(MPVerrname+"_rebin");

      TString entriesname = MPVname;
      TString redchiname = MPVname;
      entriesname.ReplaceAll("MPV", "entries");
      redchiname.ReplaceAll("MPV", "redChi");
      entries[thisPair] = (TH2I*)f->Get(entriesname);
      redChiSquare[thisPair] = (TH2F*)f->Get(redchiname);
      entries_rebin[thisPair] = (TH2I*)f->Get(entriesname+"_rebin");
      redChiSquare_rebin[thisPair] = (TH2F*)f->Get(redchiname+"_rebin");
    }

    
  }
  //f->Close();
}


void computePhiToAngles() {
  for (auto it=minPhi.begin(); it!=minPhi.end(); it++) //in practice loops over all pairs of [isEndcap][hitLayer]
  {
   std::tuple thisPair = it->first;
   int isEC = std::get<0>(it->first);
   int layer = std::get<1>(it->first);
   int minPhiValue = it->second;
   int maxPhiValue = maxPhi[thisPair];
   float angleStep = 360.0/(float(maxPhiValue-minPhiValue+1)); //angle in DEG between two consecutive phi modules
   int phiValue = minPhiValue;
   float angle = 0;
   while (phiValue <= maxPhiValue )
   {
     std::tuple thisTriplet = make_tuple(isEC, layer, phiValue);
     phiVector[thisPair].push_back(phiValue);
     phiToAngle[thisTriplet] = angle;
     angle += angleStep;
     phiValue++;
   }
  }

  //print them
  for (auto it=phiVector.begin(); it!=phiVector.end(); it++)
  {
    auto thisPair = it->first;
    int isEC = std::get<0>(it->first);
    int layer = std::get<1>(it->first);
    //std::cout << "isEndcap " << isEC << ", layer " << layer << std::endl; 
    //std::cout << "phi\tangle" << std::endl;
    int i=0;
    for (auto el=phiVector[thisPair].begin(); el!=phiVector[thisPair].end(); el++)
    {
      std::tuple thisTriplet = make_tuple(isEC, layer, *el);
      //std::cout << *el << "\t" << phiToAngle[thisTriplet] << std::endl;
      i++; //index of vector element
    }
  }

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

void fillVectors() {
  
  for (auto it=dEdxModule.begin(); it!=dEdxModule.end(); it++) {
    std::tuple thisTuple = it->first;
    int isEC = std::get<0>(it->first);
    int layer = std::get<1>(it->first);
    int phi = std::get<2>(it->first);
    int eta = std::get<3>(it->first);
    std::tuple thisPair = make_tuple(isEC, layer);
    std::tuple thisTriplet = make_tuple(isEC, layer, phi);

    if (MPV.find(thisPair) != MPV.end())
    {
      int binX,binY;
      getBinNrXY(phi, eta, binX, binY, MPV[thisPair]);
      float MPVvalue = MPV[thisPair]->GetBinContent(binX,binY);
      float MPVerrvalue = MPVerr[thisPair]->GetBinContent(binX,binY);
      float MPVvalue_rebin = MPV_rebin[thisPair]->GetBinContent(binX,binY);
      float MPVerrvalue_rebin = MPVerr_rebin[thisPair]->GetBinContent(binX,binY);
      int entvalue = entries[thisPair]->GetBinContent(binX,binY);
      float redchivalue = redChiSquare[thisPair]->GetBinContent(binX,binY);
      int entvalue_rebin = entries_rebin[thisPair]->GetBinContent(binX,binY);
      float redchivalue_rebin = redChiSquare_rebin[thisPair]->GetBinContent(binX,binY);
      float RMSvalue = it->second->GetStdDev();

      MPVmodule[thisTuple] = MPVvalue;
      RMSmodule[thisTuple] = RMSvalue;
      entModule[thisTuple] = entvalue;
      redchiModule[thisTuple] = redchivalue;

      std::tuple thisTripletEta = make_tuple(isEC, layer, eta);
      if (MPVvsRMS.count(thisTripletEta)<1)
      {
	TString title;
        formTitle(title, isEC, layer);
	TString longtitle;
        longtitle.Form("MPVvsRMS_%s_eta%i", title.Data(), eta);
        longtitle.ReplaceAll("-","m");
  	MPVvsRMS[thisTripletEta] = new TH2F("h_"+longtitle, "h_"+longtitle, 100, 0, 1, 100, 0, 2);
        c_MPVvsRMS[thisTripletEta] = new TCanvas("c_"+longtitle,"c_"+longtitle,200,10,600,480);
      }
      MPVvsRMS[thisTripletEta]->Fill(RMSvalue,MPVvalue);

      //use new error if it exists
      //(new error = from stdDev of even-odd distribution)
      //std::tuple thisTripletEta = make_tuple(isEC, layer, eta);
      if (newMPVerror.find(thisTripletEta) != newMPVerror.end()) {
	std::cout << "USING NEW MPV ERRORS!!!!!!!" << std::endl;
        MPVerrvalue = newMPVerror[thisTripletEta];
      }

      //for plots of MPV vs module eta
      x[thisTriplet].push_back(eta);
      ex[thisTriplet].push_back(0);
      y[thisTriplet].push_back(MPVvalue);
      ey[thisTriplet].push_back(MPVerrvalue);
      x_rebin[thisTriplet].push_back(eta);
      ex_rebin[thisTriplet].push_back(0);
      y_rebin[thisTriplet].push_back(MPVvalue_rebin);
      ey_rebin[thisTriplet].push_back(MPVerrvalue_rebin);
      redchi[thisTriplet].push_back(redchivalue);
      redchi_rebin[thisTriplet].push_back(redchivalue_rebin);
      ent[thisTriplet].push_back(entvalue);
      ent_rebin[thisTriplet].push_back(entvalue_rebin);

    std::tuple thisTriplet = make_tuple(isEC, layer, eta);
      //for plots of MPV vs module phi
      xx[thisTriplet].push_back(phi);
      exx[thisTriplet].push_back(0);
      yy[thisTriplet].push_back(MPVvalue);
      eyy[thisTriplet].push_back(MPVerrvalue);
      xx_rebin[thisTriplet].push_back(phi);
      exx_rebin[thisTriplet].push_back(0);
      yy_rebin[thisTriplet].push_back(MPVvalue_rebin);
      eyy_rebin[thisTriplet].push_back(MPVerrvalue_rebin);
      redchi2[thisTriplet].push_back(redchivalue);
      redchi2_rebin[thisTriplet].push_back(redchivalue_rebin);
      ent2[thisTriplet].push_back(entvalue);
      ent2_rebin[thisTriplet].push_back(entvalue_rebin);

      if (entvalue>ENTRIES_CUT && redchivalue<REDCHI_MAX_CUT && redchivalue>REDCHI_MIN_CUT)
      {
        xx_cut[thisTriplet].push_back(phi);
        exx_cut[thisTriplet].push_back(0);
        yy_cut[thisTriplet].push_back(MPVvalue);
        eyy_cut[thisTriplet].push_back(MPVerrvalue);
        redchi2_cut[thisTriplet].push_back(redchivalue);
        ent2_cut[thisTriplet].push_back(entvalue);
      }
      if (entvalue_rebin>2000 && redchivalue_rebin<20 && redchivalue_rebin>0.1)
      {
        xx_rebin_cut[thisTriplet].push_back(phi);
        exx_rebin_cut[thisTriplet].push_back(0);
        yy_rebin_cut[thisTriplet].push_back(MPVvalue_rebin);
        eyy_rebin_cut[thisTriplet].push_back(MPVerrvalue_rebin);
        redchi2_rebin_cut[thisTriplet].push_back(redchivalue_rebin);
        ent2_rebin_cut[thisTriplet].push_back(entvalue_rebin);
      }
    }
  }
  

}//fillVectors


void computeStdDev() {
  
  for (auto it=yy.begin(); it!=yy.end(); it++) {
    int isEC = std::get<0>(it->first);
    int layer = std::get<1>(it->first);
    int eta = std::get<2>(it->first);
    std::tuple thisPair = make_tuple(isEC, layer);
    std::tuple thisTriplet = make_tuple(isEC, layer, eta);

    stdev[thisPair].push_back(TMath::RMS(yy[thisTriplet].begin(), yy[thisTriplet].end()));
    stdev_rebin[thisPair].push_back(TMath::RMS(yy_rebin[thisTriplet].begin(), yy_rebin[thisTriplet].end()));
    stdev_cut[thisPair].push_back(TMath::RMS(yy_cut[thisTriplet].begin(), yy_cut[thisTriplet].end()));
    stdev_rebin_cut[thisPair].push_back(TMath::RMS(yy_rebin_cut[thisTriplet].begin(), yy_rebin_cut[thisTriplet].end()));
    stdev_x[thisPair].push_back(eta);
  }
  

}//fillVectors




void printIntArray(int array[], int size) {
      for (int i=0; i<size; i++)   std::cout << array[i] << " ";
      std::cout << std::endl;
}

int loadNewErrors() {
  ifstream fileErrors("newErrors.txt");

  if (!fileErrors.is_open()) { 
        cerr << "Error opening the file!" << endl; 
        return 1; 
  } 
  std::string line;
  
  getline(fileErrors, line); //consume header line
  //std::cout << "\n" << line << std::endl;
  while (std::getline(fileErrors, line)) {
  	std::istringstream issLine(line);
  	
      int isEC; 
      int layer;
      int eta;
      std::string trash;
      float stdDev;
      issLine >> isEC >> layer >> eta >> trash >> stdDev;
      //std::cout << "line: " << line << std::endl;
      //std:: cout << isEC << " " << layer << " " << eta << " " << trash << " " << stdDev << std::endl;
      std::tuple thisTriplet = make_tuple(isEC, layer, eta);
      newMPVerror[thisTriplet]=stdDev;

      float oldErrAvg=0;
      float tot = 0;
      for (auto it=dEdxModule.begin(); it!=dEdxModule.end(); it++) 
      {
        std::tuple thisTuple = it->first;
        int thisIsEC = std::get<0>(it->first);
        int thisLayer = std::get<1>(it->first);
        int thisPhi = std::get<2>(it->first);
        int thisEta = std::get<3>(it->first);
        std::tuple thisPair = make_tuple(thisIsEC, thisLayer);
        thisTriplet = make_tuple(thisIsEC, thisLayer, thisPhi);
	if (thisIsEC!=isEC) continue;
	if (thisLayer!=layer) continue;
	if (thisEta!=eta) continue;
	tot = tot+1.0;
        int binX,binY;
        getBinNrXY(thisPhi, thisEta, binX, binY, MPV[thisPair]);
	oldErrAvg+=MPVerr[thisPair]->GetBinContent(binX,binY);
	//std::cout << "oldErrAvg: " << oldErrAvg << std::endl;
      }
      oldErrAvg=oldErrAvg/tot;
      oldMPVerror[thisTriplet]=oldErrAvg;

      //std:: cout << isEC << " " << layer << " " << eta << " " << oldErrAvg << " " << stdDev << std::endl;
  }


  //std::cout << "print newMPVerror" << std::endl;
  //for (auto aa=newMPVerror.begin(); aa!=newMPVerror.end(); aa++)
  //{
  //    std::cout << std::get<0>(aa->first) << "\t" <<  std::get<1>(aa->first) << "\t" <<  std::get<2>(aa->first) << "\t" << aa->second << std::endl;
  //}
  return 0;
} //loadNewErrors

void printOutliers()
{
  ofstream outliersFile;//print phi,eta for each module
  outliersFile.open ("outliers.txt");

  outliersFile << "isEC" << "\t" << "layer" << "\t" << "phi" << "\t" << "eta" << "\t" << "mpv" << "\t" << "(mpv-mean)/rms" << "\t" << "rms" << "\t" << "(rms-mean)/rms" << "\t" << "entries" << "\t" << "redChiSq" <<endl;	

  float inf=1.1/0;
  for (auto it=MPVmodule.begin(); it!=MPVmodule.end(); it++)
    {
    std::tuple thisTuple = it->first;
    int isEC = std::get<0>(it->first);
    int layer = std::get<1>(it->first);
    int phi = std::get<2>(it->first);
    int eta = std::get<3>(it->first);
    std::tuple thisPair = make_tuple(isEC, layer);
    std::tuple thisTriplet = make_tuple(isEC, layer, eta);

    float MPVvalue = it->second;
    float rms  = RMS_MPVSameEta[thisTriplet];
    float mean = mean_MPVSameEta[thisTriplet];
    float RMSvalue = RMSmodule[thisTuple];
    float rms_rms  = RMS_RMSSameEta[thisTriplet];
    float mean_rms = mean_RMSSameEta[thisTriplet];
    float entries = entModule[thisTuple];
    float redchi = redchiModule[thisTuple];
 
    //std::cout << MPVvalue << " " << rms << " " << mean << std::endl;

    if (isEC!=0) continue;  //skip endcap
    if (layer==0) continue; //skip IBL
    if (entries<ENTRIES_CUT) continue; //skip modules with low entries
    
    bool bad = false;
    float dist = fabs((MPVvalue-mean)/rms);
    float dist_rms = fabs((RMSvalue-mean_rms)/rms_rms);

    if (dist>3) {
	    if (rms!=0.0) //when rms==0 all module have the same MPV (and dist=inf is selected as bad)--> module not to be flagged BAD
	    bad=true;
    }
    if (dist_rms>3) {
	    if (rms_rms!=0.0) //when rms_rms==0 all module have the same RMS (and dist_rms=inf is selected as bad)--> module not to be flagged BAD
	    bad=true;
    }
    if (redchi>10 && redchi!=inf) bad=true;
   // if (redchi>10) bad=true;
    if (bad)
      {
    std::cout << "isEC " << isEC << ", layer: " << layer << ", phi: " << phi << ", eta: " << eta << std::endl;
    //std::cout << "dist: " << dist << "(MPVvalue-mean)/rms" << (MPVvalue-mean)/rms << endl;
    std::cout << "mean_rms: " << mean_rms << ", rms_rms: " << rms_rms << ", dits_rms: " << dist_rms << std::endl;
    std::cout << "dist: " << dist << "(RMSvalue-mean_rms)/rms_rms" << (RMSvalue-mean_rms)/rms_rms << endl;
    std::cout << "\n" << std::endl;
        //this is an outlier!
	outliersFile << isEC << "\t" << layer << "\t" << phi << "\t" << eta << "\t" << MPVvalue << "\t" << (MPVvalue-mean)/rms << "\t" << RMSvalue << "\t" << (RMSvalue-mean_rms)/rms_rms << "\t" << entries << "\t" << redchi << endl;	
	
      }
    }
}


void step3(TString type)
{
        inputfile.Form("step2_%s.root", type.Data());
	loadMap(type);
	loadNewErrors();
	fillVectors();
	computePhiToAngles();

    //================================= PRINT PHI-ETA MAP OF MODULES TO FILE ==========================================================
    //to check that correspond to the map produced in step1 (macro.C) and I did not map wrong the values of isEC,layer,phi,eta
    //CHECK IS OK!!
    ofstream myfile;//print phi,eta for each module
    myfile.open ("phi-eta_map_step3.txt");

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

    //+================================ Load maps ===================================================
    TFile *f = new TFile(inputfile, "READ");
    TH2F * MPV_bar_IBL = (TH2F*)f->Get("MPV_Barrel_IBL");
    TH2F * MPVerr_bar_IBL = (TH2F*)f->Get("MPVerr_Barrel_IBL");
    TH2F * MPV_bar_L0 = (TH2F*)f->Get("MPV_Barrel_L0");
    TH2F * MPVerr_bar_L0 = (TH2F*)f->Get("MPVerr_Barrel_L0");
    TH2F * MPV_bar_L1 = (TH2F*)f->Get("MPV_Barrel_L1");
    TH2F * MPVerr_bar_L1 = (TH2F*)f->Get("MPVerr_Barrel_L1");
    TH2F * MPV_bar_L2 = (TH2F*)f->Get("MPV_Barrel_L2");
    TH2F * MPVerr_bar_L2 = (TH2F*)f->Get("MPVerr_Barrel_L2");

    TH2F * MPV_bar_IBL_rebin = (TH2F*)f->Get("MPV_Barrel_IBL_rebin");
    TH2F * MPVerr_bar_IBL_rebin = (TH2F*)f->Get("MPVerr_Barrel_IBL_rebin");
    TH2F * MPV_bar_L0_rebin = (TH2F*)f->Get("MPV_Barrel_L0_rebin");
    TH2F * MPVerr_bar_L0_rebin = (TH2F*)f->Get("MPVerr_Barrel_L0_rebin");
    TH2F * MPV_bar_L1_rebin = (TH2F*)f->Get("MPV_Barrel_L1_rebin");
    TH2F * MPVerr_bar_L1_rebin = (TH2F*)f->Get("MPVerr_Barrel_L1_rebin");
    TH2F * MPV_bar_L2_rebin = (TH2F*)f->Get("MPV_Barrel_L2_rebin");
    TH2F * MPVerr_bar_L2_rebin = (TH2F*)f->Get("MPVerr_Barrel_L2_rebin");


    //========================================== 1 curve per layer ======================================================
/*

    TCanvas *c1 = new TCanvas("Barrel","Barrel",200,10,600,480);
    c1->cd();

    //========= Barrel IBL phi6 vs eta ============================
    int binX,binY;
    int N_barIBLphi6 = 9; //number of points
    getBinNrXY(6, -4, binX, binY, MPV_bar_IBL);//first point phi=6, eta=-4
    Double_t x_barIBLphi6[N_barIBLphi6];
    Double_t y_barIBLphi6[N_barIBLphi6];
    Double_t ex_barIBLphi6[N_barIBLphi6];
    Double_t ey_barIBLphi6[N_barIBLphi6];
	    int eta=-4;
    for (int i=0; i<N_barIBLphi6; i++) { 
	    x_barIBLphi6[i] = eta;
	    y_barIBLphi6[i] = MPV_bar_IBL->GetBinContent(binX,binY);
	    ex_barIBLphi6[i] = 0;
	    ey_barIBLphi6[i] = MPVerr_bar_IBL->GetBinContent(binX,binY);
            eta++;
	    binY++; //increase eta (X), not phi (Y) bin
	    std::cout << y_barIBLphi6[i] << std::endl;
            };

    TGraphErrors* gr_barIBLphi6 = new TGraphErrors(N_barIBLphi6,x_barIBLphi6,y_barIBLphi6,ex_barIBLphi6,ey_barIBLphi6);
    gr_barIBLphi6->SetTitle("Barrel IBL phi=6");
    gr_barIBLphi6->SetMarkerColor(kBlue);
    gr_barIBLphi6->SetLineColor(kBlue);
    gr_barIBLphi6->SetMarkerStyle(21);

    gr_barIBLphi6->Draw("ALP");

    gr_barIBLphi6->GetXaxis()->SetTitle("module eta");
    gr_barIBLphi6->GetYaxis()->SetTitle("MPV");
    //========= Barrel Layer0 phi10 vs eta ============================

    int N_barL0phi10 = 9; //number of points
    getBinNrXY(10, -4, binX, binY, MPV_bar_L0);//first point phi=10, eta=-4
    Double_t x_barL0phi10[N_barL0phi10];
    Double_t y_barL0phi10[N_barL0phi10];
    Double_t ex_barL0phi10[N_barL0phi10];
    Double_t ey_barL0phi10[N_barL0phi10];
	    eta=-4;
    for (int i=0; i<N_barL0phi10; i++) { 
	    x_barL0phi10[i] = eta;
	    y_barL0phi10[i] = MPV_bar_L0->GetBinContent(binX,binY);
	    ex_barL0phi10[i] = 0;
	    ey_barL0phi10[i] = MPVerr_bar_L0->GetBinContent(binX,binY);
            eta++;
	    binY++; //increase eta (X), not phi (Y) bin
	    std::cout << y_barL0phi10[i] << std::endl;
            };

    TGraphErrors* gr_barL0phi10 = new TGraphErrors(N_barL0phi10,x_barL0phi10,y_barL0phi10,ex_barL0phi10,ey_barL0phi10);
    gr_barL0phi10->SetTitle("Barrel L0 phi=10");
    gr_barL0phi10->SetMarkerColor(kRed);
    gr_barL0phi10->SetLineColor(kRed);
    gr_barL0phi10->SetMarkerStyle(21);

    gr_barL0phi10->Draw("LP");

    //========= Barrel Layer1 phi18 vs eta ============================

    int N_barL1phi18 = 9; //number of points
    getBinNrXY(18, -4, binX, binY, MPV_bar_L1);//first point phi=18, eta=-4
    Double_t x_barL1phi18[N_barL1phi18];
    Double_t y_barL1phi18[N_barL1phi18];
    Double_t ex_barL1phi18[N_barL1phi18];
    Double_t ey_barL1phi18[N_barL1phi18];
	    eta=-4;
    for (int i=0; i<N_barL1phi18; i++) { 
	    x_barL1phi18[i] = eta;
	    y_barL1phi18[i] = MPV_bar_L1->GetBinContent(binX,binY);
	    ex_barL1phi18[i] = 0;
	    ey_barL1phi18[i] = MPVerr_bar_L1->GetBinContent(binX,binY);
            eta++;
	    binY++; //increase eta (X), not phi (Y) bin
	    std::cout << y_barL1phi18[i] << std::endl;
            };

    TGraphErrors* gr_barL1phi18 = new TGraphErrors(N_barL1phi18,x_barL1phi18,y_barL1phi18,ex_barL1phi18,ey_barL1phi18);
    gr_barL1phi18->SetTitle("Barrel L1 phi=18");
    gr_barL1phi18->SetMarkerColor(kGreen);
    gr_barL1phi18->SetLineColor(kGreen);
    gr_barL1phi18->SetMarkerStyle(21);

    gr_barL1phi18->Draw("LP");

    //========= Barrel Layer2 phi25 vs eta ============================

    int N_barL2phi25 = 9; //number of points
    getBinNrXY(25, -4, binX, binY, MPV_bar_L2);//first point phi=25, eta=-4
    Double_t x_barL2phi25[N_barL2phi25];
    Double_t y_barL2phi25[N_barL2phi25];
    Double_t ex_barL2phi25[N_barL2phi25];
    Double_t ey_barL2phi25[N_barL2phi25];
	    eta=-4;
    for (int i=0; i<N_barL2phi25; i++) { 
	    x_barL2phi25[i] = eta;
	    y_barL2phi25[i] = MPV_bar_L2->GetBinContent(binX,binY);
	    ex_barL2phi25[i] = 0;
	    ey_barL2phi25[i] = 0; //MPVerr_bar_L2->GetBinContent(binX,binY);
            eta++;
	    binY++; //increase eta (X), not phi (Y) bin
	    std::cout << y_barL2phi25[i] << std::endl;
            };

    TGraphErrors* gr_barL2phi25 = new TGraphErrors(N_barL2phi25,x_barL2phi25,y_barL2phi25,ex_barL2phi25,ey_barL2phi25);
    gr_barL2phi25->SetTitle("Barrel L2 phi=25");
    gr_barL2phi25->SetMarkerColor(kMagenta);
    gr_barL2phi25->SetLineColor(kMagenta);
    gr_barL2phi25->SetMarkerStyle(21);

    gr_barL2phi25->Draw("LP");

    c1->BuildLegend();



    gStyle->SetOptTitle(0); 
    */
////////////////////////////////////////////////// MPV vs MODULE ETA //////////////////////////////////////////////////////////////////////////
    //==================================== BARREL LAYER 1, 1 curve for different phi, vs eta ==================================================
    std::vector<Color_t> colors = {
	    kBlue, kCyan, kGreen, kRed, kMagenta, kOrange, kYellow,
	    kBlue+2, kCyan+2, kGreen+2, kRed+2, kMagenta+2, kOrange+2, kYellow+2
    };

    TCanvas *c2 = new TCanvas("Barrel_L1 vs eta","Barrel_L1 vs eta",200,10,600,480);
    TCanvas *c2_r = new TCanvas("Barrel_L1_rebin vs eta","Barrel_L1_rebin vs eta",200,10,600,480);
    c2->cd();
    c2->SetGrid(1,1);
    c2_r->SetGrid(1,1);

   // for (auto col=colors.begin(); col!=colors.end(); col++) {
   //   colors.push_back(*col+2);
   // }

    std::vector<TGraphErrors*> gr;
    std::vector<TGraphErrors*> gr_r;
    int count=-1;
    int colorcount=0;
    for (auto curve = x.begin(); curve!=x.end(); curve++) {
      int isEC = std::get<0>(curve->first);
      int layer = std::get<1>(curve->first);
      int phi = std::get<2>(curve->first);
      //int eta = std::get<3>(curve->first);
      if (isEC != 0) continue; //select barrel
      if (layer != 2) continue; //select layer1
      count++;
	  //  std::cout << count << std::endl;
      //if ( (count%5) != 0 ) continue;
      //if (!contains({0,6,12,19,25,31,37},count)) continue;
      if (!contains({0,19,10,29},count)) continue;
      std::tuple thisTriplet = make_tuple(isEC,layer,phi);
      std::tuple thisPair = make_tuple(isEC,layer);
      gr.push_back(new TGraphErrors(x[thisTriplet].size(), &(x[thisTriplet][0]), &(y[thisTriplet][0]), &(ex[thisTriplet][0]), &(ey[thisTriplet][0]) ) );
      gr_r.push_back(new TGraphErrors(x_rebin[thisTriplet].size(), &(x_rebin[thisTriplet][0]), &(y_rebin[thisTriplet][0]), &(ex_rebin[thisTriplet][0]), &(ey_rebin[thisTriplet][0]) ) );
  
      TString thisTitle;
      //thisTitle.Form("%s_phi%i", MPV[thisPair]->GetName(), phi);
      thisTitle.Form("%s %.0f#circ", MPV[thisPair]->GetName(), phiToAngle[thisTriplet]);
      gr.back()->SetTitle(thisTitle);
      gr.back()->SetMarkerColor(colors[colorcount]);
      gr.back()->SetLineColor(colors[colorcount]);
      gr.back()->SetMarkerStyle(21);
      gr_r.back()->SetTitle(thisTitle);
      gr_r.back()->SetMarkerColor(colors[colorcount]);
      gr_r.back()->SetLineColor(colors[colorcount]);
      gr_r.back()->SetMarkerStyle(21);
      colorcount++;
  
  
      gr.back()->GetXaxis()->SetTitle("module eta");
      gr.back()->GetYaxis()->SetTitle("MPV");
      gr_r.back()->GetXaxis()->SetTitle("module eta");
      gr_r.back()->GetYaxis()->SetTitle("MPV");
  
      if (gr.back()==*gr.begin())   { 
	      c2->cd();
	      gr.back()->Draw("ALP"); 
	      c2_r->cd();
	      gr_r.back()->Draw("ALP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
      else { 
	      c2->cd();
	      gr.back()->Draw("LP"); 
	      c2_r->cd();
	      gr_r.back()->Draw("LP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
    }
    //adjust Y axis range
    float yMin=10;
    float yMax=0;
    float yMin_r=10;
    float yMax_r=0;
    for (auto graph=gr.begin(); graph!=gr.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin) yMin=ymin;
      if (ymax>yMax) yMax=ymax;
    }
    for (auto graph=gr_r.begin(); graph!=gr_r.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin_r) yMin_r=ymin;
      if (ymax>yMax_r) yMax_r=ymax;
    }
    if (yMin<0) yMin=0;
    if (yMin_r<0) yMin_r=0;
    //yMax=1.5;
    //yMax_r=1.5;
    gr[0]->GetYaxis()->SetRangeUser(yMin,yMax);
    gr_r[0]->GetYaxis()->SetRangeUser(yMin_r,yMax_r);
    //TPaveLabel *title = new TPaveLabel(.11,.95,.35,.99,"Barrel L1","brndc"); 
    //title->Draw(); 
    //c2->SetTitle("Barrel L1");
    c2->BuildLegend();
    c2_r->BuildLegend();


    //==================================== BARREL LAYER 2, 1 curve for different phi, vs eta ==================================================
    TCanvas *c3 = new TCanvas("Barrel_L2 vs eta","Barrel_L2 vs eta",200,10,600,480);
    c3->cd();
    c3->SetGrid(1,1);
    TCanvas *c3_r = new TCanvas("Barrel_L2_rebin vs eta","Barrel_L2_rebin vs eta",200,10,600,480);
    c3_r->SetGrid(1,1);

   // for (auto col=colors.begin(); col!=colors.end(); col++) {
   //   colors.push_back(*col+2);
   // }

    std::vector<TGraphErrors*> grBL2;
    std::vector<TGraphErrors*> grBL2_r;
    count=-1;
    colorcount=0;
    for (auto curve = x.begin(); curve!=x.end(); curve++) {
      int isEC = std::get<0>(curve->first);
      int layer = std::get<1>(curve->first);
      int phi = std::get<2>(curve->first);
      //int eta = std::get<3>(curve->first);
      if (isEC != 0) continue; //select barrel
      if (layer != 3) continue; //select layer1
      count++;
	  //  std::cout << count << std::endl;
      //if ( (count%5) != 0 ) continue;
      if (!contains({0,26,13,39},count)) continue;
      std::tuple thisTriplet = make_tuple(isEC,layer,phi);
      std::tuple thisPair = make_tuple(isEC,layer);
      grBL2.push_back(new TGraphErrors(x[thisTriplet].size(), &(x[thisTriplet][0]), &(y[thisTriplet][0]), &(ex[thisTriplet][0]), &(ey[thisTriplet][0]) ) );
      grBL2_r.push_back(new TGraphErrors(x_rebin[thisTriplet].size(), &(x_rebin[thisTriplet][0]), &(y_rebin[thisTriplet][0]), &(ex_rebin[thisTriplet][0]), &(ey_rebin[thisTriplet][0]) ) );
  
      TString thisTitle;
      //thisTitle.Form("%s_phi%i", MPV[thisPair]->GetName(), phi);
      thisTitle.Form("%s %.0f#circ", MPV[thisPair]->GetName(), phiToAngle[thisTriplet]);
      grBL2.back()->SetTitle(thisTitle);
      grBL2.back()->SetMarkerColor(colors[colorcount]);
      grBL2.back()->SetLineColor(colors[colorcount]);
      grBL2.back()->SetMarkerStyle(21);
      grBL2_r.back()->SetTitle(thisTitle);
      grBL2_r.back()->SetMarkerColor(colors[colorcount]);
      grBL2_r.back()->SetLineColor(colors[colorcount]);
      grBL2_r.back()->SetMarkerStyle(21);
      colorcount++;
  
  
      grBL2.back()->GetXaxis()->SetTitle("module eta");
      grBL2.back()->GetYaxis()->SetTitle("MPV");
      grBL2_r.back()->GetXaxis()->SetTitle("module eta");
      grBL2_r.back()->GetYaxis()->SetTitle("MPV");
  
      if (grBL2.back()==*grBL2.begin())   {
	      c3->cd(); 
	      grBL2.back()->Draw("ALP"); 
	      c3_r->cd(); 
	      grBL2_r.back()->Draw("ALP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
      else { 
	      c3->cd();
	      grBL2.back()->Draw("LP"); 
	      c3_r->cd();
	      grBL2_r.back()->Draw("LP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
    }
    //adjust Y axis range
    yMin=10;
    yMax=0;
    yMin_r=10;
    yMax_r=0;
    for (auto graph=grBL2.begin(); graph!=grBL2.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin) yMin=ymin;
      if (ymax>yMax) yMax=ymax;
    }
    for (auto graph=grBL2_r.begin(); graph!=grBL2_r.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin_r) yMin_r=ymin;
      if (ymax>yMax_r) yMax_r=ymax;
    }
    if (yMin<0) yMin=0;
    if (yMin_r<0) yMin_r=0;
    //yMax=1.5;
    //yMax_r=1.5;
    grBL2[0]->GetYaxis()->SetRangeUser(yMin,yMax);
    grBL2_r[0]->GetYaxis()->SetRangeUser(yMin_r,yMax_r);
    //TPaveLabel *title = new TPaveLabel(.11,.95,.35,.99,"Barrel L1","brndc"); 
    //title->Draw(); 
    //c3->SetTitle("Barrel L1");
    c3->BuildLegend();
    c3_r->BuildLegend();

    //==================================== BARREL LAYER 0, 1 curve for different phi, vs eta ==================================================
    TCanvas *c4 = new TCanvas("Barrel_L0 vs eta","Barrel_L0 vs eta",200,10,600,480);
    c4->cd();
    c4->SetGrid(1,1);
    TCanvas *c4_r = new TCanvas("Barrel_L0_rebin vs eta","Barrel_L0_rebin vs eta",200,10,600,480);
    c4_r->SetGrid(1,1);

   // for (auto col=colors.begin(); col!=colors.end(); col++) {
   //   colors.push_back(*col+2);
   // }

    std::vector<TGraphErrors*> grBL0;
    std::vector<TGraphErrors*> grBL0_r;
    count=-1;
    colorcount=0;
    for (auto curve = x.begin(); curve!=x.end(); curve++) {
      int isEC = std::get<0>(curve->first);
      int layer = std::get<1>(curve->first);
      int phi = std::get<2>(curve->first);
      //int eta = std::get<3>(curve->first);
      if (isEC != 0) continue; //select barrel
      if (layer != 1) continue; //select layer1
      count++;
	  //  std::cout << count << std::endl;
      //if ( (count%5) != 0 ) continue;
      if (!contains({0,11,6,17},count)) continue;
      std::tuple thisTriplet = make_tuple(isEC,layer,phi);
      std::tuple thisPair = make_tuple(isEC,layer);
      grBL0.push_back(new TGraphErrors(x[thisTriplet].size(), &(x[thisTriplet][0]), &(y[thisTriplet][0]), &(ex[thisTriplet][0]), &(ey[thisTriplet][0]) ) );
      grBL0_r.push_back(new TGraphErrors(x_rebin[thisTriplet].size(), &(x_rebin[thisTriplet][0]), &(y_rebin[thisTriplet][0]), &(ex_rebin[thisTriplet][0]), &(ey_rebin[thisTriplet][0]) ) );
  
      TString thisTitle;
      //thisTitle.Form("%s_phi%i", MPV[thisPair]->GetName(), phi);
      thisTitle.Form("%s %.0f#circ", MPV[thisPair]->GetName(), phiToAngle[thisTriplet]);
      grBL0.back()->SetTitle(thisTitle);
      grBL0.back()->SetMarkerColor(colors[colorcount]);
      grBL0.back()->SetLineColor(colors[colorcount]);
      grBL0.back()->SetMarkerStyle(21);
      grBL0_r.back()->SetTitle(thisTitle);
      grBL0_r.back()->SetMarkerColor(colors[colorcount]);
      grBL0_r.back()->SetLineColor(colors[colorcount]);
      grBL0_r.back()->SetMarkerStyle(21);
      colorcount++;
  
  
      grBL0.back()->GetXaxis()->SetTitle("module eta");
      grBL0.back()->GetYaxis()->SetTitle("MPV");
      grBL0_r.back()->GetXaxis()->SetTitle("module eta");
      grBL0_r.back()->GetYaxis()->SetTitle("MPV");
  
      if (grBL0.back()==*grBL0.begin())   { 
	      c4->cd();
	      grBL0.back()->Draw("ALP"); 
	      c4_r->cd();
	      grBL0_r.back()->Draw("ALP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
      else { 
	      c4->cd();
	      grBL0.back()->Draw("LP"); 
	      c4_r->cd();
	      grBL0_r.back()->Draw("LP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
    }
    //adjust Y axis range
    yMin=10;
    yMax=0;
    yMin_r=10;
    yMax_r=0;
    for (auto graph=grBL0.begin(); graph!=grBL0.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin) yMin=ymin;
      if (ymax>yMax) yMax=ymax;
    }
    for (auto graph=grBL0_r.begin(); graph!=grBL0_r.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin_r) yMin_r=ymin;
      if (ymax>yMax_r) yMax_r=ymax;
    }
    if (yMin<0) yMin=0;
    if (yMin_r<0) yMin_r=0;
    //yMax=1.5;
    //yMax_r=1.5;
    grBL0[0]->GetYaxis()->SetRangeUser(yMin,yMax);
    grBL0_r[0]->GetYaxis()->SetRangeUser(yMin_r,yMax_r);
    //TPaveLabel *title = new TPaveLabel(.11,.95,.35,.99,"Barrel L1","brndc"); 
    //title->Draw(); 
    //c4->SetTitle("Barrel L1");
    c4->BuildLegend();
    c4_r->BuildLegend();

    //==================================== BARREL IBL, 1 curve for different phi, vs eta ==================================================
    TCanvas *c5 = new TCanvas("Barrel_IBL vs eta","Barrel_IBL vs eta",200,10,600,480);
    c5->cd();
    c5->SetGrid(1,1);
    TCanvas *c5_r = new TCanvas("Barrel_IBL_rebin vs eta","Barrel_IBL_rebin vs eta",200,10,600,480);
    c5_r->SetGrid(1,1);

   // for (auto col=colors.begin(); col!=colors.end(); col++) {
   //   colors.push_back(*col+2);
   // }

    std::vector<TGraphErrors*> grBIBL;
    std::vector<TGraphErrors*> grBIBL_r;
    count=-1;
    colorcount=0;
    for (auto curve = x.begin(); curve!=x.end(); curve++) {
      int isEC = std::get<0>(curve->first);
      int layer = std::get<1>(curve->first);
      int phi = std::get<2>(curve->first);
      //int eta = std::get<3>(curve->first);
      if (isEC != 0) continue; //select barrel
      if (layer != 0) continue; //select layer1
      count++;
	  //  std::cout << count << std::endl;
      //if ( (count%5) != 0 ) continue;
      if (!contains({0,7,4,11},count)) continue;
      std::tuple thisTriplet = make_tuple(isEC,layer,phi);
      std::tuple thisPair = make_tuple(isEC,layer);
      //skipping 3D modules (first and last 4 eta modules):
      grBIBL.push_back(new TGraphErrors(x[thisTriplet].size()-8, &(x[thisTriplet][4]), &(y[thisTriplet][4]), &(ex[thisTriplet][4]), &(ey[thisTriplet][4]) ) );
      grBIBL_r.push_back(new TGraphErrors(x_rebin[thisTriplet].size()-8, &(x_rebin[thisTriplet][4]), &(y_rebin[thisTriplet][4]), &(ex_rebin[thisTriplet][4]), &(ey_rebin[thisTriplet][4]) ) );
  
      TString thisTitle;
      //thisTitle.Form("%s_phi%i", MPV[thisPair]->GetName(), phi);
      thisTitle.Form("%s %.0f#circ", MPV[thisPair]->GetName(), phiToAngle[thisTriplet]);
      grBIBL.back()->SetTitle(thisTitle);
      grBIBL.back()->SetMarkerColor(colors[colorcount]);
      grBIBL.back()->SetLineColor(colors[colorcount]);
      grBIBL.back()->SetMarkerStyle(21);
      grBIBL_r.back()->SetTitle(thisTitle);
      grBIBL_r.back()->SetMarkerColor(colors[colorcount]);
      grBIBL_r.back()->SetLineColor(colors[colorcount]);
      grBIBL_r.back()->SetMarkerStyle(21);
      colorcount++;
  
  
      grBIBL.back()->GetXaxis()->SetTitle("module eta");
      grBIBL.back()->GetYaxis()->SetTitle("MPV");
      grBIBL_r.back()->GetXaxis()->SetTitle("module eta");
      grBIBL_r.back()->GetYaxis()->SetTitle("MPV");
  
      if (grBIBL.back()==*grBIBL.begin())   { 
	      c5->cd();
	      grBIBL.back()->Draw("ALP"); 
	      c5_r->cd();
	      grBIBL_r.back()->Draw("ALP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
      else { 
	      c5->cd();
	      grBIBL.back()->Draw("LP"); 
	      c5_r->cd();
	      grBIBL_r.back()->Draw("LP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
    }
    //adjust Y axis range
    yMin=10;
    yMax=0;
    yMin_r=10;
    yMax_r=0;
    for (auto graph=grBIBL.begin(); graph!=grBIBL.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin) yMin=ymin;
      if (ymax>yMax) yMax=ymax;
    }
    for (auto graph=grBIBL_r.begin(); graph!=grBIBL_r.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin_r) yMin_r=ymin;
      if (ymax>yMax_r) yMax_r=ymax;
    }
    if (yMin<0) yMin=0;
    if (yMin_r<0) yMin_r=0;
    //yMax=1.5;
    //yMax_r=1.5;
    grBIBL[0]->GetYaxis()->SetRangeUser(yMin,yMax);
    grBIBL_r[0]->GetYaxis()->SetRangeUser(yMin_r,yMax_r);
    //TPaveLabel *title = new TPaveLabel(.11,.95,.35,.99,"Barrel L1","brndc"); 
    //title->Draw(); 
    //c5->SetTitle("Barrel L1");
    c5->BuildLegend();
    c5_r->BuildLegend();
/*
    //========= Barrel IBL phi6 vs eta ============================

    int binX,binY;
    int N_barL1phi6 = 9; //number of points
    getBinNrXY(6, -4, binX, binY, MPV_bar_L1);//first point phi=6, eta=-4
    Double_t x_barL1phi6[N_barL1phi6];
    Double_t y_barL1phi6[N_barL1phi6];
    Double_t ex_barL1phi6[N_barL1phi6];
    Double_t ey_barL1phi6[N_barL1phi6];
	    int eta=-4;
    for (int i=0; i<N_barL1phi6; i++) { 
	    x_barL1phi6[i] = eta;
	    y_barL1phi6[i] = MPV_bar_L1->GetBinContent(binX,binY);
	    ex_barL1phi6[i] = 0;
	    ey_barL1phi6[i] = MPVerr_bar_L1->GetBinContent(binX,binY);
            eta++;
	    binY++; //increase eta (X), not phi (Y) bin
	    std::cout << y_barL1phi6[i] << std::endl;
            };

    TGraphErrors* gr_barL1phi6 = new TGraphErrors(N_barL1phi6,x_barL1phi6,y_barL1phi6,ex_barL1phi6,ey_barL1phi6);
    gr_barL1phi6->SetTitle("Barrel L1 phi=6");
    gr_barL1phi6->SetMarkerColor(kBlue);
    gr_barL1phi6->SetLineColor(kBlue);
    gr_barL1phi6->SetMarkerStyle(21);

    gr_barL1phi6->Draw("ALP");

    gr_barL1phi6->GetXaxis()->SetTitle("module eta");
    gr_barL1phi6->GetYaxis()->SetTitle("MPV");

*/

   //Save the plots
   TString outputfile;
   outputfile.Form("step3_%s.root", type.Data());
   TFile *myOutFile = TFile::Open(outputfile,"RECREATE");
   c2->Write();
   c3->Write();
   c4->Write();
   c5->Write();
   c2_r->Write();
   c3_r->Write();
   c4_r->Write();
   c5_r->Write();


////////////////////////////////////////////////// MPV vs MODULE PHI //////////////////////////////////////////////////////////////////////////
    //==================================== BARREL LAYER 1 ==================================================

    TCanvas *C2 = new TCanvas("Barrel_L1 vs phi","Barrel_L1 vs phi",200,10,600,480);
    TCanvas *C2_r = new TCanvas("Barrel_L1_rebin vs phi","Barrel_L1_rebin vs phi",200,10,600,480);
    C2->cd();
    C2->SetGrid(1,1);
    C2_r->SetGrid(1,1);

   // for (auto col=colors.begin(); col!=colors.end(); col++) {
   //   colors.push_back(*col+2);
   // }

    std::vector<TGraphErrors*> GR;
    std::vector<TGraphErrors*> GR_r;
    count=-1;
    colorcount=0;
    for (auto curve = xx.begin(); curve!=xx.end(); curve++) {
      int isEC = std::get<0>(curve->first);
      int layer = std::get<1>(curve->first);
      int eta = std::get<2>(curve->first);
      //int eta = std::get<3>(curve->first);
      if (isEC != 0) continue; //select barrel
      if (layer != 2) continue; //select layer1
      if (fabs(eta)>3) continue; //plot only |eta|<=3 (TEMPORARY)
      count++;
	  //  std::cout << count << std::endl;
      //if ( (count%5) != 0 ) continue;
      //if (!contains({0,19,10,29},count)) continue;
      std::tuple thisTriplet = make_tuple(isEC,layer,eta);
      std::tuple thisPair = make_tuple(isEC,layer);
      GR.push_back(new TGraphErrors(xx[thisTriplet].size(), &(xx[thisTriplet][0]), &(yy[thisTriplet][0]), &(exx[thisTriplet][0]), &(eyy[thisTriplet][0]) ) );
      GR_r.push_back(new TGraphErrors(xx_rebin[thisTriplet].size(), &(xx_rebin[thisTriplet][0]), &(yy_rebin[thisTriplet][0]), &(exx_rebin[thisTriplet][0]), &(eyy_rebin[thisTriplet][0]) ) );
  
      TString thisTitle;
      //thisTitle.Form("%s %.0f#circ", MPV[thisPair]->GetName(), phiToAngle[thisTriplet]);
      thisTitle.Form("%s eta %i", MPV[thisPair]->GetName(), eta);
      GR.back()->SetTitle(thisTitle);
      GR.back()->SetMarkerColor(colors[colorcount]);
      GR.back()->SetLineColor(colors[colorcount]);
      GR.back()->SetMarkerStyle(21);
      GR_r.back()->SetTitle(thisTitle);
      GR_r.back()->SetMarkerColor(colors[colorcount]);
      GR_r.back()->SetLineColor(colors[colorcount]);
      GR_r.back()->SetMarkerStyle(21);
      colorcount++;
  
  
      GR.back()->GetXaxis()->SetTitle("module phi");
      GR.back()->GetYaxis()->SetTitle("MPV");
      GR_r.back()->GetXaxis()->SetTitle("module phi");
      GR_r.back()->GetYaxis()->SetTitle("MPV");
  
      if (GR.back()==*GR.begin())   { 
	      C2->cd();
	      GR.back()->Draw("ALP"); 
	      C2_r->cd();
	      GR_r.back()->Draw("ALP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
      else { 
	      C2->cd();
	      GR.back()->Draw("LP"); 
	      C2_r->cd();
	      GR_r.back()->Draw("LP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
    }
    //adjust Y axis range
    yMin=10;
    yMax=0;
    yMin_r=10;
    yMax_r=0;
    for (auto graph=GR.begin(); graph!=GR.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin) yMin=ymin;
      if (ymax>yMax) yMax=ymax;
    }
    for (auto graph=GR_r.begin(); graph!=GR_r.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin_r) yMin_r=ymin;
      if (ymax>yMax_r) yMax_r=ymax;
    }
    if (yMin<0) yMin=0;
    if (yMin_r<0) yMin_r=0;
    //yMax=1.5;
    //yMax_r=1.5;
    GR[0]->GetYaxis()->SetRangeUser(yMin,yMax);
    GR_r[0]->GetYaxis()->SetRangeUser(yMin_r,yMax_r);
    //TPaveLabel *title = new TPaveLabel(.11,.95,.35,.99,"Barrel L1","brndc"); 
    //title->Draw(); 
    //c2->SetTitle("Barrel L1");
    C2->BuildLegend();
    C2_r->BuildLegend();


    //==================================== BARREL LAYER 2 ==================================================
    TCanvas *C3 = new TCanvas("Barrel_L2 vs phi","Barrel_L2 vs phi",200,10,600,480);
    C3->cd();
    C3->SetGrid(1,1);
    TCanvas *C3_r = new TCanvas("Barrel_L2_rebin vs phi","Barrel_L2_rebin vs phi",200,10,600,480);
    C3_r->SetGrid(1,1);

   // for (auto col=colors.begin(); col!=colors.end(); col++) {
   //   colors.push_back(*col+2);
   // }

    std::vector<TGraphErrors*> GRBL2;
    std::vector<TGraphErrors*> GRBL2_r;
    count=-1;
    colorcount=0;
    for (auto curve = xx.begin(); curve!=xx.end(); curve++) {
      int isEC = std::get<0>(curve->first);
      int layer = std::get<1>(curve->first);
      int eta = std::get<2>(curve->first);
      //int eta = std::get<3>(curve->first);
      if (isEC != 0) continue; //select barrel
      if (layer != 3) continue; //select layer1
      if (fabs(eta)>3) continue; //plot only |eta|<=3 (TEMPORARY)
      count++;
	  //  std::cout << count << std::endl;
      //if (!contains({0,26,13,39},count)) continue;
      std::tuple thisTriplet = make_tuple(isEC,layer,eta);
      std::tuple thisPair = make_tuple(isEC,layer);
      GRBL2.push_back(new TGraphErrors(xx[thisTriplet].size(), &(xx[thisTriplet][0]), &(yy[thisTriplet][0]), &(exx[thisTriplet][0]), &(eyy[thisTriplet][0]) ) );
      GRBL2_r.push_back(new TGraphErrors(xx_rebin[thisTriplet].size(), &(xx_rebin[thisTriplet][0]), &(yy_rebin[thisTriplet][0]), &(exx_rebin[thisTriplet][0]), &(eyy_rebin[thisTriplet][0]) ) );
  
      TString thisTitle;
      //thisTitle.Form("%s_phi%i", MPV[thisPair]->GetName(), phi);
      //thisTitle.Form("%s %.0f#circ", MPV[thisPair]->GetName(), phiToAngle[thisTriplet]);
      thisTitle.Form("%s eta %i", MPV[thisPair]->GetName(), eta);
      GRBL2.back()->SetTitle(thisTitle);
      GRBL2.back()->SetMarkerColor(colors[colorcount]);
      GRBL2.back()->SetLineColor(colors[colorcount]);
      GRBL2.back()->SetMarkerStyle(21);
      GRBL2_r.back()->SetTitle(thisTitle);
      GRBL2_r.back()->SetMarkerColor(colors[colorcount]);
      GRBL2_r.back()->SetLineColor(colors[colorcount]);
      GRBL2_r.back()->SetMarkerStyle(21);
      colorcount++;
  
  
      GRBL2.back()->GetXaxis()->SetTitle("module phi");
      GRBL2.back()->GetYaxis()->SetTitle("MPV");
      GRBL2_r.back()->GetXaxis()->SetTitle("module phi");
      GRBL2_r.back()->GetYaxis()->SetTitle("MPV");
  
      if (GRBL2.back()==*GRBL2.begin())   {
	      C3->cd(); 
	      GRBL2.back()->Draw("ALP"); 
	      C3_r->cd(); 
	      GRBL2_r.back()->Draw("ALP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
      else { 
	      C3->cd();
	      GRBL2.back()->Draw("LP"); 
	      C3_r->cd();
	      GRBL2_r.back()->Draw("LP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
    }
    //adjust Y axis range
    yMin=10;
    yMax=0;
    yMin_r=10;
    yMax_r=0;
    for (auto graph=GRBL2.begin(); graph!=GRBL2.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin) yMin=ymin;
      if (ymax>yMax) yMax=ymax;
    }
    for (auto graph=GRBL2_r.begin(); graph!=GRBL2_r.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin_r) yMin_r=ymin;
      if (ymax>yMax_r) yMax_r=ymax;
    }
    if (yMin<0) yMin=0;
    if (yMin_r<0) yMin_r=0;
    //yMax=1.5;
    //yMax_r=1.5;
    GRBL2[0]->GetYaxis()->SetRangeUser(yMin,yMax);
    GRBL2_r[0]->GetYaxis()->SetRangeUser(yMin_r,yMax_r);
    //TPaveLabel *title = new TPaveLabel(.11,.95,.35,.99,"Barrel L1","brndc"); 
    //title->Draw(); 
    //c3->SetTitle("Barrel L1");
    C3->BuildLegend();
    C3_r->BuildLegend();

    //==================================== BARREL LAYER 0 ==================================================
    TCanvas *C4 = new TCanvas("Barrel_L0 vs phi","Barrel_L0 vs phi",200,10,600,480);
    C4->cd();
    C4->SetGrid(1,1);
    TCanvas *C4_r = new TCanvas("Barrel_L0_rebin vs phi","Barrel_L0_rebin vs phi",200,10,600,480);
    C4_r->SetGrid(1,1);

   // for (auto col=colors.begin(); col!=colors.end(); col++) {
   //   colors.push_back(*col+2);
   // }

    std::vector<TGraphErrors*> GRBL0;
    std::vector<TGraphErrors*> GRBL0_r;
    count=-1;
    colorcount=0;
    for (auto curve = xx.begin(); curve!=xx.end(); curve++) {
      int isEC = std::get<0>(curve->first);
      int layer = std::get<1>(curve->first);
      int eta = std::get<2>(curve->first);
      //int eta = std::get<3>(curve->first);
      if (isEC != 0) continue; //select barrel
      if (layer != 1) continue; //select layer1
      if (fabs(eta)>3) continue; //plot only |eta|<=3 (TEMPORARY)
      count++;
	  //  std::cout << count << std::endl;
      //if (!contains({0,11,6,17},count)) continue;
      std::tuple thisTriplet = make_tuple(isEC,layer,eta);
      std::tuple thisPair = make_tuple(isEC,layer);
      GRBL0.push_back(new TGraphErrors(xx[thisTriplet].size(), &(xx[thisTriplet][0]), &(yy[thisTriplet][0]), &(exx[thisTriplet][0]), &(eyy[thisTriplet][0]) ) );
      GRBL0_r.push_back(new TGraphErrors(xx_rebin[thisTriplet].size(), &(xx_rebin[thisTriplet][0]), &(yy_rebin[thisTriplet][0]), &(exx_rebin[thisTriplet][0]), &(eyy_rebin[thisTriplet][0]) ) );
  
      TString thisTitle;
      //thisTitle.Form("%s_phi%i", MPV[thisPair]->GetName(), phi);
      //thisTitle.Form("%s %.0f#circ", MPV[thisPair]->GetName(), phiToAngle[thisTriplet]);
      thisTitle.Form("%s eta %i", MPV[thisPair]->GetName(), eta);
      GRBL0.back()->SetTitle(thisTitle);
      GRBL0.back()->SetMarkerColor(colors[colorcount]);
      GRBL0.back()->SetLineColor(colors[colorcount]);
      GRBL0.back()->SetMarkerStyle(21);
      GRBL0_r.back()->SetTitle(thisTitle);
      GRBL0_r.back()->SetMarkerColor(colors[colorcount]);
      GRBL0_r.back()->SetLineColor(colors[colorcount]);
      GRBL0_r.back()->SetMarkerStyle(21);
      colorcount++;
  
  
      GRBL0.back()->GetXaxis()->SetTitle("module phi");
      GRBL0.back()->GetYaxis()->SetTitle("MPV");
      GRBL0_r.back()->GetXaxis()->SetTitle("module phi");
      GRBL0_r.back()->GetYaxis()->SetTitle("MPV");
  
      if (GRBL0.back()==*GRBL0.begin())   { 
	      C4->cd();
	      GRBL0.back()->Draw("ALP"); 
	      C4_r->cd();
	      GRBL0_r.back()->Draw("ALP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
      else { 
	      C4->cd();
	      GRBL0.back()->Draw("LP"); 
	      C4_r->cd();
	      GRBL0_r.back()->Draw("LP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
    }
    //adjust Y axis range
    yMin=10;
    yMax=0;
    yMin_r=10;
    yMax_r=0;
    for (auto graph=GRBL0.begin(); graph!=GRBL0.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin) yMin=ymin;
      if (ymax>yMax) yMax=ymax;
    }
    for (auto graph=GRBL0_r.begin(); graph!=GRBL0_r.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin_r) yMin_r=ymin;
      if (ymax>yMax_r) yMax_r=ymax;
    }
    if (yMin<0) yMin=0;
    if (yMin_r<0) yMin_r=0;
    //yMax=1.5;
    //yMax_r=1.5;
    GRBL0[0]->GetYaxis()->SetRangeUser(yMin,yMax);
    GRBL0_r[0]->GetYaxis()->SetRangeUser(yMin_r,yMax_r);
    //TPaveLabel *title = new TPaveLabel(.11,.95,.35,.99,"Barrel L1","brndc"); 
    //title->Draw(); 
    //c4->SetTitle("Barrel L1");
    C4->BuildLegend();
    C4_r->BuildLegend();

    //==================================== BARREL IBL ==================================================
    TCanvas *C5 = new TCanvas("Barrel_IBL vs phi","Barrel_IBL vs phi",200,10,600,480);
    C5->cd();
    C5->SetGrid(1,1);
    TCanvas *C5_r = new TCanvas("Barrel_IBL_rebin vs phi","Barrel_IBL_rebin vs phi",200,10,600,480);
    C5_r->SetGrid(1,1);

   // for (auto col=colors.begin(); col!=colors.end(); col++) {
   //   colors.push_back(*col+2);
   // }

    std::vector<TGraphErrors*> GRBIBL;
    std::vector<TGraphErrors*> GRBIBL_r;
    count=-1;
    colorcount=0;
    for (auto curve = xx.begin(); curve!=xx.end(); curve++) {
      int isEC = std::get<0>(curve->first);
      int layer = std::get<1>(curve->first);
      int eta = std::get<2>(curve->first);
      //int eta = std::get<3>(curve->first);
      if (isEC != 0) continue; //select barrel
      if (layer != 0) continue; //select layer1
      if (fabs(eta)>3) continue; //plot only |eta|<=3 (TEMPORARY)
      count++;
	  //  std::cout << count << std::endl;
      //if ( (count%5) != 0 ) continue;
      //if (!contains({0,7,4,11},count)) continue;
      //if (!contains({-6,-5,-4,-3,-2,-1,0,1,2,3,4,5,},eta)) continue;
      std::tuple thisTriplet = make_tuple(isEC,layer,eta);
      std::tuple thisPair = make_tuple(isEC,layer);
      //skipping 3D modules (first and last 4 eta modules):
      GRBIBL.push_back(new TGraphErrors(xx[thisTriplet].size(), &(xx[thisTriplet][0]), &(yy[thisTriplet][0]), &(exx[thisTriplet][0]), &(eyy[thisTriplet][0]) ) );
      GRBIBL_r.push_back(new TGraphErrors(xx_rebin[thisTriplet].size(), &(xx_rebin[thisTriplet][0]), &(yy_rebin[thisTriplet][0]), &(exx_rebin[thisTriplet][0]), &(eyy_rebin[thisTriplet][0]) ) );
  
      TString thisTitle;
      //thisTitle.Form("%s_phi%i", MPV[thisPair]->GetName(), phi);
      //thisTitle.Form("%s %.0f#circ", MPV[thisPair]->GetName(), phiToAngle[thisTriplet]);
      thisTitle.Form("%s eta %i", MPV[thisPair]->GetName(), eta);
      GRBIBL.back()->SetTitle(thisTitle);
      GRBIBL.back()->SetMarkerColor(colors[colorcount]);
      GRBIBL.back()->SetLineColor(colors[colorcount]);
      GRBIBL.back()->SetMarkerStyle(21);
      GRBIBL_r.back()->SetTitle(thisTitle);
      GRBIBL_r.back()->SetMarkerColor(colors[colorcount]);
      GRBIBL_r.back()->SetLineColor(colors[colorcount]);
      GRBIBL_r.back()->SetMarkerStyle(21);
      colorcount++;
  
  
      GRBIBL.back()->GetXaxis()->SetTitle("module phi");
      GRBIBL.back()->GetYaxis()->SetTitle("MPV");
      GRBIBL_r.back()->GetXaxis()->SetTitle("module phi");
      GRBIBL_r.back()->GetYaxis()->SetTitle("MPV");
  
      if (GRBIBL.back()==*GRBIBL.begin())   { 
	      C5->cd();
	      GRBIBL.back()->Draw("ALP"); 
	      C5_r->cd();
	      GRBIBL_r.back()->Draw("ALP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
      else { 
	      C5->cd();
	      GRBIBL.back()->Draw("LP"); 
	      C5_r->cd();
	      GRBIBL_r.back()->Draw("LP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
    }
    //adjust Y axis range
    yMin=10;
    yMax=0;
    yMin_r=10;
    yMax_r=0;
    for (auto graph=GRBIBL.begin(); graph!=GRBIBL.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin) yMin=ymin;
      if (ymax>yMax) yMax=ymax;
    }
    for (auto graph=GRBIBL_r.begin(); graph!=GRBIBL_r.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin_r) yMin_r=ymin;
      if (ymax>yMax_r) yMax_r=ymax;
    }
    if (yMin<0) yMin=0;
    if (yMin_r<0) yMin_r=0;
    //yMax=1.5;
    //yMax_r=1.5;
    GRBIBL[0]->GetYaxis()->SetRangeUser(yMin,yMax);
    GRBIBL_r[0]->GetYaxis()->SetRangeUser(yMin_r,yMax_r);
    //TPaveLabel *title = new TPaveLabel(.11,.95,.35,.99,"Barrel L1","brndc"); 
    //title->Draw(); 
    //c5->SetTitle("Barrel L1");
    C5->BuildLegend();
    C5_r->BuildLegend();

   //Save the plots
   C2->Write();
   C3->Write();
   C4->Write();
   C5->Write();
   C2_r->Write();
   C3_r->Write();
   C4_r->Write();
   C5_r->Write();


/*
/////////////////////////////////////// NEW vs OLD errors ////////////////////////////////////////////
    //==================================== BARREL LAYER 0 ==================================================
    TCanvas *CE4 = new TCanvas("Errors: Barrel_L0","Errors: Barrel_L0",200,10,600,480);
    CE4->cd();
    CE4->SetGrid(1,1);
//    TCanvas *CE4_r = new TCanvas("Barrel_L0_rebin vs phi","Barrel_L0_rebin vs phi",200,10,600,480);
    CE4_r->SetGrid(1,1);

   // for (auto col=colors.begin(); col!=colors.end(); col++) {
   //   colors.push_back(*col+2);
   // }

    std::vector<TGraphErrors*> GREBL0;
//    std::vector<TGraphErrors*> GREBL0_r;
    count=-1;
    colorcount=0;
    for (auto curve = xx.begin(); curve!=xx.end(); curve++) {
      int isEC = std::get<0>(curve->first);
      int layer = std::get<1>(curve->first);
      int eta = std::get<2>(curve->first);
      //int eta = std::get<3>(curve->first);
      if (isEC != 0) continue; //select barrel
      if (layer != 1) continue; //select layer1
      if (fabs(eta)>3) continue; //plot only |eta|<=3 (TEMPORARY)
      count++;
	  //  std::cout << count << std::endl;
      //if (!contains({0,11,6,17},count)) continue;
      std::tuple thisTriplet = make_tuple(isEC,layer,eta);
      std::tuple thisPair = make_tuple(isEC,layer);
      GREBL0.push_back(new TGraphErrors(xx[thisTriplet].size(), &(xx[thisTriplet][0]), &(yy[thisTriplet][0]), &(exx[thisTriplet][0]), &(eyy[thisTriplet][0]) ) );
      GREBL0_r.push_back(new TGraphErrors(xx_rebin[thisTriplet].size(), &(xx_rebin[thisTriplet][0]), &(yy_rebin[thisTriplet][0]), &(exx_rebin[thisTriplet][0]), &(eyy_rebin[thisTriplet][0]) ) );
  
      TString thisTitle;
      //thisTitle.Form("%s_phi%i", MPV[thisPair]->GetName(), phi);
      //thisTitle.Form("%s %.0f#circ", MPV[thisPair]->GetName(), phiToAngle[thisTriplet]);
      thisTitle.Form("%s eta %i", MPV[thisPair]->GetName(), eta);
      GREBL0.back()->SetTitle(thisTitle);
      GREBL0.back()->SetMarkerColor(colors[colorcount]);
      GREBL0.back()->SetLineColor(colors[colorcount]);
      GREBL0.back()->SetMarkerStyle(21);
      GREBL0_r.back()->SetTitle(thisTitle);
      GREBL0_r.back()->SetMarkerColor(colors[colorcount]);
      GREBL0_r.back()->SetLineColor(colors[colorcount]);
      GREBL0_r.back()->SetMarkerStyle(21);
      colorcount++;
  
  
      GREBL0.back()->GetXaxis()->SetTitle("module phi");
      GREBL0.back()->GetYaxis()->SetTitle("MPV");
      GREBL0_r.back()->GetXaxis()->SetTitle("module phi");
      GREBL0_r.back()->GetYaxis()->SetTitle("MPV");
  
      if (GREBL0.back()==*GREBL0.begin())   { 
	      CE4->cd();
	      GREBL0.back()->Draw("ALP"); 
	      CE4_r->cd();
	      GREBL0_r.back()->Draw("ALP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
      else { 
	      CE4->cd();
	      GREBL0.back()->Draw("LP"); 
	      CE4_r->cd();
	      GREBL0_r.back()->Draw("LP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
    }
    //adjust Y axis range
    yMin=10;
    yMax=0;
    yMin_r=10;
    yMax_r=0;
    for (auto graph=GREBL0.begin(); graph!=GREBL0.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin) yMin=ymin;
      if (ymax>yMax) yMax=ymax;
    }
    for (auto graph=GREBL0_r.begin(); graph!=GREBL0_r.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin_r) yMin_r=ymin;
      if (ymax>yMax_r) yMax_r=ymax;
    }
    if (yMin<0) yMin=0;
    if (yMin_r<0) yMin_r=0;
    //yMax=1.5;
    //yMax_r=1.5;
    GREBL0[0]->GetYaxis()->SetRangeUser(yMin,yMax);
    GREBL0_r[0]->GetYaxis()->SetRangeUser(yMin_r,yMax_r);
    //TPaveLabel *title = new TPaveLabel(.11,.95,.35,.99,"Barrel L1","brndc"); 
    //title->Draw(); 
    //c4->SetTitle("Barrel L1");
    CE4->BuildLegend();
    CE4_r->BuildLegend();

    //==================================== BARREL IBL ==================================================
    TCanvas *C5 = new TCanvas("Barrel_IBL vs phi","Barrel_IBL vs phi",200,10,600,480);
    C5->cd();
    C5->SetGrid(1,1);
    TCanvas *C5_r = new TCanvas("Barrel_IBL_rebin vs phi","Barrel_IBL_rebin vs phi",200,10,600,480);
    C5_r->SetGrid(1,1);

   // for (auto col=colors.begin(); col!=colors.end(); col++) {
   //   colors.push_back(*col+2);
   // }

    std::vector<TGraphErrors*> GRBIBL;
    std::vector<TGraphErrors*> GRBIBL_r;
    count=-1;
    colorcount=0;
    for (auto curve = xx.begin(); curve!=xx.end(); curve++) {
      int isEC = std::get<0>(curve->first);
      int layer = std::get<1>(curve->first);
      int eta = std::get<2>(curve->first);
      //int eta = std::get<3>(curve->first);
      if (isEC != 0) continue; //select barrel
      if (layer != 0) continue; //select layer1
      if (fabs(eta)>3) continue; //plot only |eta|<=3 (TEMPORARY)
      count++;
	  //  std::cout << count << std::endl;
      //if ( (count%5) != 0 ) continue;
      //if (!contains({0,7,4,11},count)) continue;
      //if (!contains({-6,-5,-4,-3,-2,-1,0,1,2,3,4,5,},eta)) continue;
      std::tuple thisTriplet = make_tuple(isEC,layer,eta);
      std::tuple thisPair = make_tuple(isEC,layer);
      //skipping 3D modules (first and last 4 eta modules):
      GRBIBL.push_back(new TGraphErrors(xx[thisTriplet].size(), &(xx[thisTriplet][0]), &(yy[thisTriplet][0]), &(exx[thisTriplet][0]), &(eyy[thisTriplet][0]) ) );
      GRBIBL_r.push_back(new TGraphErrors(xx_rebin[thisTriplet].size(), &(xx_rebin[thisTriplet][0]), &(yy_rebin[thisTriplet][0]), &(exx_rebin[thisTriplet][0]), &(eyy_rebin[thisTriplet][0]) ) );
  
      TString thisTitle;
      //thisTitle.Form("%s_phi%i", MPV[thisPair]->GetName(), phi);
      //thisTitle.Form("%s %.0f#circ", MPV[thisPair]->GetName(), phiToAngle[thisTriplet]);
      thisTitle.Form("%s eta %i", MPV[thisPair]->GetName(), eta);
      GRBIBL.back()->SetTitle(thisTitle);
      GRBIBL.back()->SetMarkerColor(colors[colorcount]);
      GRBIBL.back()->SetLineColor(colors[colorcount]);
      GRBIBL.back()->SetMarkerStyle(21);
      GRBIBL_r.back()->SetTitle(thisTitle);
      GRBIBL_r.back()->SetMarkerColor(colors[colorcount]);
      GRBIBL_r.back()->SetLineColor(colors[colorcount]);
      GRBIBL_r.back()->SetMarkerStyle(21);
      colorcount++;
  
  
      GRBIBL.back()->GetXaxis()->SetTitle("module phi");
      GRBIBL.back()->GetYaxis()->SetTitle("MPV");
      GRBIBL_r.back()->GetXaxis()->SetTitle("module phi");
      GRBIBL_r.back()->GetYaxis()->SetTitle("MPV");
  
      if (GRBIBL.back()==*GRBIBL.begin())   { 
	      C5->cd();
	      GRBIBL.back()->Draw("ALP"); 
	      C5_r->cd();
	      GRBIBL_r.back()->Draw("ALP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
      else { 
	      C5->cd();
	      GRBIBL.back()->Draw("LP"); 
	      C5_r->cd();
	      GRBIBL_r.back()->Draw("LP"); 
        //std::cout << thisTitle << " Draw(ALP)" << std::endl;
      }
    }
    //adjust Y axis range
    yMin=10;
    yMax=0;
    yMin_r=10;
    yMax_r=0;
    for (auto graph=GRBIBL.begin(); graph!=GRBIBL.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin) yMin=ymin;
      if (ymax>yMax) yMax=ymax;
    }
    for (auto graph=GRBIBL_r.begin(); graph!=GRBIBL_r.end(); graph++)
    { 
      float xmin,ymin,xmax,ymax;
      ymin = (*graph)->GetYaxis()->GetXmin();
      ymax = (*graph)->GetYaxis()->GetXmax();
      if (ymin<yMin_r) yMin_r=ymin;
      if (ymax>yMax_r) yMax_r=ymax;
    }
    if (yMin<0) yMin=0;
    if (yMin_r<0) yMin_r=0;
    //yMax=1.5;
    //yMax_r=1.5;
    GRBIBL[0]->GetYaxis()->SetRangeUser(yMin,yMax);
    GRBIBL_r[0]->GetYaxis()->SetRangeUser(yMin_r,yMax_r);
    //TPaveLabel *title = new TPaveLabel(.11,.95,.35,.99,"Barrel L1","brndc"); 
    //title->Draw(); 
    //c5->SetTitle("Barrel L1");
    C5->BuildLegend();
    C5_r->BuildLegend();

   //Save the plots
   C2->Write();
   C3->Write();
   C4->Write();
   C5->Write();
   C2_r->Write();
   C3_r->Write();
   C4_r->Write();
   C5_r->Write();





*/

std::map<std::tuple<int,int>,TCanvas*> c_RMSSameLayer; //dEdxModule[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,TH1F*> RMSSameLayer; //dEdxModule[IsEndcap][hitLayer]

std::map<std::tuple<int>,TCanvas*> c_RMSvsEta; //dEdxModule[IsEndcap] //Barrel or Endcap
std::map<std::tuple<int,int>,std::vector<float>> x_eta; //x[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,std::vector<float>> y_rms; //y[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,TGraph*> RMSvsEta; //x[IsEndcap][hitLayer]
//std::map<std::tuple<int,int>,std::vector<float>> ex_eta; //x[IsEndcap][hitLayer]
//std::map<std::tuple<int,int>,std::vector<float>> ey_rms; //y[IsEndcap][hitLayer]
	for (auto it=MPVmodule.begin(); it!=MPVmodule.end(); it++)
	{
          std::tuple thisTuple = it->first;
          int isEC = std::get<0>(it->first);
          int layer = std::get<1>(it->first);
          int phi = std::get<2>(it->first);
          int eta = std::get<3>(it->first);
          std::tuple thisPair = make_tuple(isEC, layer);
          std::tuple thisTriplet = make_tuple(isEC, layer, eta);
		std::cout << "EC=" <<isEC << " L=" << layer << " eta=" << eta << " MPV=" << it->second << std::endl;


	  if (MPVSameEta.count(thisTriplet)<1)
	  {
	    TString titleLayer, titleEta, thisTitle;
            formTitle(titleLayer, isEC, layer);
	    titleEta.Form("eta%i", eta);
            titleEta.ReplaceAll("-","m");
            thisTitle.Form("MPVsameEta_%s_%s", titleLayer.Data(), titleEta.Data());
	    float binWidth = 0.005;
	    float minBin = 0.0;
	    float maxBin = 2.0;
	    int nbins = (maxBin-minBin)/binWidth;
	    TString yTitle;
	    yTitle.Form("Entries/%.3f", binWidth);
	    MPVSameEta[thisTriplet] = new TH1F(thisTitle, thisTitle, nbins, minBin, maxBin);
            thisTitle.Form("c_MPVsameEta_%s_%s", titleLayer.Data(), titleEta.Data());
	    c_MPVSameEta[thisTriplet] = new TCanvas(thisTitle, thisTitle);
	    MPVSameEta[thisTriplet]->GetXaxis()->SetTitle("MPV");
	    MPVSameEta[thisTriplet]->GetYaxis()->SetTitle(yTitle);
	  }

          auto hist = MPVSameEta[thisTriplet];
          auto canv = c_MPVSameEta[thisTriplet];
	  canv->cd();
	  if (entModule[thisTuple]>ENTRIES_CUT) {
            hist->Fill(it->second); //fill with the MPV value in the hist of corresponding eta
	  }
        
	}

	std::cout << "MPVSameEta.size=" << MPVSameEta.size() << " c_MPVSameEta.size=" << c_MPVSameEta.size() << std::endl;

	int countPage=0;
	for (auto it=MPVSameEta.begin(); it!=MPVSameEta.end(); it++)
	{
          countPage++;
	  it->second->Write();

          int isEC = std::get<0>(it->first);
          int layer = std::get<1>(it->first);
          int eta = std::get<2>(it->first);
          std::tuple thisPair = make_tuple(isEC, layer);
          std::tuple thisTriplet = it->first;
	  

	  //add hists to pdf
          auto hist = MPVSameEta[thisTriplet];
          auto canv = c_MPVSameEta[thisTriplet];
	  canv->cd();
          gStyle->SetOptStat(111111);
          hist->Draw(); //fill with the MPV value in the hist of corresponding eta
	  std::cout << "countPage=" << countPage << std::endl;
	  if(countPage==1) {
	    canv->Print("MPVsameEta.pdf[");     // Opens output file for multipage
	    canv->Print("MPVsameEta.pdf");     // First page with one histogram
	  }
	  if (countPage==MPVSameEta.size()) {
	    canv->Print("MPVsameEta.pdf");     // First page with one histogram
	    canv->Print("MPVsameEta.pdf]");   // Finished; close the multipage file
	  }
	  if (countPage<MPVSameEta.size() && countPage>1)
	    canv->Print("MPVsameEta.pdf");     // First page with one histogram

	  //Fill RMS per layer histograms
	  if (RMSSameLayer.count(thisPair)<1)
	  {
	    TString titleLayer, thisTitle;
            formTitle(titleLayer, isEC, layer);
            thisTitle.Form("RMSsameLayer_%s", titleLayer.Data());
	    float binWidth = 0.002;
	    float minBin = 0.0;
	    float maxBin = 0.5;
	    int nbins = (maxBin-minBin)/binWidth;
	    TString yTitle;
	    yTitle.Form("Entries/%.3f", binWidth);
	    RMSSameLayer[thisPair] = new TH1F(thisTitle, thisTitle, nbins, minBin, maxBin);
            thisTitle.Form("c_RMSsameLayer_%s", titleLayer.Data());
	    c_RMSSameLayer[thisPair] = new TCanvas(thisTitle, thisTitle);
	    RMSSameLayer[thisPair]->GetXaxis()->SetTitle("RMS_{#eta}");
	    RMSSameLayer[thisPair]->GetYaxis()->SetTitle(yTitle);
	  }
	  float rms = hist->GetStdDev();
	  RMSSameLayer[thisPair]->Fill(rms);

	  x_eta[thisPair].push_back(eta);
	  y_rms[thisPair].push_back(rms);;
	  //ex_eta[thisPair].push_back(0);
	  //ey_rms[thisPair].push_back(0);

	  //save rms,mean in dedicated maps
	  //float rms = hist->GetStdDev();
	  float mean = hist->GetMean();
	  RMS_MPVSameEta[thisTriplet] = rms;
	  mean_MPVSameEta[thisTriplet] = mean;

	}

	countPage=0;
	for (auto it=RMSSameLayer.begin(); it!=RMSSameLayer.end(); it++)
	{
	  countPage++;
          std::tuple thisPair = it->first;
          auto hist = RMSSameLayer[thisPair];
          auto canv = c_RMSSameLayer[thisPair];
	  canv->cd();
          gStyle->SetOptStat(111111);
          hist->Draw(); //fill with the MPV value in the hist of corresponding eta
	  hist->Write();
	  canv->Write();
	  if(countPage==1) {
	    canv->Print("RMSSameLayer.pdf[");     // Opens output file for multipage
	    canv->Print("RMSSameLayer.pdf");     // First page with one histogram
	  }
	  else if (countPage==RMSSameLayer.size()) {
	    canv->Print("RMSSameLayer.pdf");     // First page with one histogram
	    canv->Print("RMSSameLayer.pdf]");   // Finished; close the multipage file
	  }
	  else
	    canv->Print("RMSSameLayer.pdf");     // First page with one histogram
	}

	countPage=0;
	for (auto it=x_eta.begin(); it!=x_eta.end(); it++)
	{
	  countPage++;
          std::tuple thisPair = it->first;
          int isEC = std::get<0>(it->first);
          int layer = std::get<1>(it->first);
          std::tuple thisSinglet = make_tuple(isEC);

	  if (RMSvsEta.count(thisPair)<1)
	  {
	    TString titleIsEc, titleLayer, thisTitle;
	    if (c_RMSvsEta.count(thisSinglet)<1)
	    {
	      if (isEC==0) titleIsEc="Barrel";
	      else if (isEC<0) titleIsEc="ECm2";
	      else if (isEC>0) titleIsEc="EC2";
              thisTitle.Form("c_RMSvsEta_%s", titleIsEc.Data());
	      c_RMSvsEta[thisSinglet] = new TCanvas(thisTitle, thisTitle);
	    }
            formTitle(titleLayer, isEC, layer);
	    RMSvsEta[thisPair] = new TGraph(x_eta[thisPair].size(), &(x_eta[thisPair][0]), &(y_rms[thisPair][0])); 
            thisTitle.Form("RMSvsEta_%s", titleLayer.Data());
	    RMSvsEta[thisPair]->SetTitle(thisTitle);
	    RMSvsEta[thisPair]->GetXaxis()->SetTitle("module #eta");
	    RMSvsEta[thisPair]->GetYaxis()->SetTitle("RMS_{#eta}");
	  }
          auto canv = c_RMSvsEta[thisSinglet];
          auto graph = RMSvsEta[thisPair];
          graph->SetMarkerColor(colors[countPage]);
          graph->SetLineColor(colors[countPage]);
          graph->SetMarkerStyle(21);
	  canv->cd();
	  canv->SetGrid();
	  if (canv->GetListOfPrimitives()->First() == 0)
	  {
 	    graph->Draw("ALP");
	  }
	  else
	  {
 	    graph->Draw("LP");
	  }
	}

	countPage=0;
	for (auto it=c_RMSvsEta.begin(); it!=c_RMSvsEta.end(); it++)
	{
	  countPage++;
	  auto canv = it->second;
	  canv->BuildLegend();
	  canv->Write();
	  if(countPage==1) {
	    canv->Print("RMSvsEta.pdf[");     // Opens output file for multipage
	    canv->Print("RMSvsEta.pdf");     // First page with one histogram
	  }
	  else if (countPage==c_RMSvsEta.size()) {
	    canv->Print("RMSvsEta.pdf");     // First page with one histogram
	    canv->Print("RMSvsEta.pdf]");   // Finished; close the multipage file
	  }
	  else
	    canv->Print("RMSvsEta.pdf");     // First page with one histogram
	}







std::map<std::tuple<int,int>,TCanvas*> c_RMSRMSSameLayer; //dEdxModule[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,TH1F*> RMSRMSSameLayer; //dEdxModule[IsEndcap][hitLayer]

std::map<std::tuple<int>,TCanvas*> c_RMSRMSvsEta; //dEdxModule[IsEndcap] //Barrel or Endcap
std::map<std::tuple<int,int>,std::vector<float>> x_eta_rms; //x[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,std::vector<float>> y_rms_rms; //y[IsEndcap][hitLayer]
std::map<std::tuple<int,int>,TGraph*> RMSRMSvsEta; //x[IsEndcap][hitLayer]
//std::map<std::tuple<int,int>,std::vector<float>> ex_eta; //x[IsEndcap][hitLayer]
//std::map<std::tuple<int,int>,std::vector<float>> ey_rms; //y[IsEndcap][hitLayer]
	for (auto it=dEdxModule.begin(); it!=dEdxModule.end(); it++)
	{
          std::tuple thisTuple = it->first;
          int isEC = std::get<0>(it->first);
          int layer = std::get<1>(it->first);
          int phi = std::get<2>(it->first);
          int eta = std::get<3>(it->first);
          std::tuple thisPair = make_tuple(isEC, layer);
          std::tuple thisTriplet = make_tuple(isEC, layer, eta);

/////////////// TEMPORARY: TRY TO CHANGE X AXIS RANGE ///////////////////////////////
//	  it->second->GetXaxis()->SetRangeUser(0,5);
///////////////////// END TEMPORARY ////////////////////////////////////////////////////
	  float rms = it->second->GetStdDev();

/////////////// TEMPORARY: TRY TO USE FWHM INSTEAD OF RMS ///////////////////////////////
//        int bin1 =    it->second->FindFirstBinAbove(it->second->GetMaximum()/2);
//        int bin2 =    it->second->FindLastBinAbove(it->second->GetMaximum()/2);
//        double fwhm = it->second->GetBinCenter(bin2) - it->second->GetBinCenter(bin1);
//	rms = fwhm;
///////////////////// END TEMPORARY ////////////////////////////////////////////////////


		std::cout << "EC=" <<isEC << " L=" << layer << " eta=" << eta << " rms=" << rms << std::endl;


	  if (RMSSameEta.count(thisTriplet)<1)
	  {
	    TString titleLayer, titleEta, thisTitle;
            formTitle(titleLayer, isEC, layer);
	    titleEta.Form("eta%i", eta);
            titleEta.ReplaceAll("-","m");
            thisTitle.Form("RMSsameEta_%s_%s", titleLayer.Data(), titleEta.Data());
	    float binWidth = 0.005;
	    //float binWidth = 0.05; // TEMPORARY FOR FWHM
	    float minBin = 0.0;
	    float maxBin = 1.0;
	    int nbins = (maxBin-minBin)/binWidth;
	    TString yTitle;
	    yTitle.Form("Entries/%.3f", binWidth);
	    RMSSameEta[thisTriplet] = new TH1F(thisTitle, thisTitle, nbins, minBin, maxBin);
            thisTitle.Form("c_RMSsameEta_%s_%s", titleLayer.Data(), titleEta.Data());
	    c_RMSSameEta[thisTriplet] = new TCanvas(thisTitle, thisTitle);
	    RMSSameEta[thisTriplet]->GetXaxis()->SetTitle("RMS");
	    RMSSameEta[thisTriplet]->GetYaxis()->SetTitle(yTitle);
	  }

	  
          auto hist = RMSSameEta[thisTriplet];
          auto canv = c_RMSSameEta[thisTriplet];
	  canv->cd();
       	  if (entModule[thisTuple]>ENTRIES_CUT) { //skip modules with low entries 
	    hist->Fill(rms); //fill with the MPV value in the hist of corresponding eta
	  }

        
	}

	std::cout << "RMSSameEta.size=" << RMSSameEta.size() << " c_RMSSameEta.size=" << c_RMSSameEta.size() << std::endl;

	countPage=0;
	for (auto it=RMSSameEta.begin(); it!=RMSSameEta.end(); it++)
	{
          countPage++;
	  it->second->Write();

          int isEC = std::get<0>(it->first);
          int layer = std::get<1>(it->first);
          int eta = std::get<2>(it->first);
          std::tuple thisPair = make_tuple(isEC, layer);
          std::tuple thisTriplet = it->first;
	  

	  //add hists to pdf
          auto hist = RMSSameEta[thisTriplet];
          auto canv = c_RMSSameEta[thisTriplet];
	  canv->cd();
          gStyle->SetOptStat(111111);
          hist->Draw(); //fill with the RMS value in the hist of corresponding eta
	  std::cout << "countPage=" << countPage << std::endl;
	  if(countPage==1) {
	    canv->Print("RMSsameEta.pdf[");     // Opens output file for multipage
	    canv->Print("RMSsameEta.pdf");     // First page with one histogram
	  }
	  if (countPage==RMSSameEta.size()) {
	    canv->Print("RMSsameEta.pdf");     // First page with one histogram
	    canv->Print("RMSsameEta.pdf]");   // Finished; close the multipage file
	  }
	  if (countPage<RMSSameEta.size() && countPage>1)
	    canv->Print("RMSsameEta.pdf");     // First page with one histogram

	  //Fill RMSRMS per layer histograms
	  if (RMSRMSSameLayer.count(thisPair)<1)
	  {
	    TString titleLayer, thisTitle;
            formTitle(titleLayer, isEC, layer);
            thisTitle.Form("RMSRMSsameLayer_%s", titleLayer.Data());
	    float binWidth = 0.002;
	    float minBin = 0.0;
	    float maxBin = 0.5;
	    int nbins = (maxBin-minBin)/binWidth;
	    TString yTitle;
	    yTitle.Form("Entries/%.3f", binWidth);
	    RMSRMSSameLayer[thisPair] = new TH1F(thisTitle, thisTitle, nbins, minBin, maxBin);
            thisTitle.Form("c_RMSRMSsameLayer_%s", titleLayer.Data());
	    c_RMSRMSSameLayer[thisPair] = new TCanvas(thisTitle, thisTitle);
	    RMSRMSSameLayer[thisPair]->GetXaxis()->SetTitle("RMSRMS_{#eta}");
	    RMSRMSSameLayer[thisPair]->GetYaxis()->SetTitle(yTitle);
	  }
	  float rms = hist->GetStdDev();
	  RMSRMSSameLayer[thisPair]->Fill(rms);

	  x_eta[thisPair].push_back(eta);
	  y_rms[thisPair].push_back(rms);;
	  //ex_eta[thisPair].push_back(0);
	  //ey_rms[thisPair].push_back(0);

	  //save rms,mean in dedicated maps
	  //float rms = hist->GetStdDev();
	  float mean = hist->GetMean();
	  RMS_RMSSameEta[thisTriplet] = rms;
	  mean_RMSSameEta[thisTriplet] = mean;

	}

	countPage=0;
	for (auto it=RMSRMSSameLayer.begin(); it!=RMSRMSSameLayer.end(); it++)
	{
	  countPage++;
          std::tuple thisPair = it->first;
          auto hist = RMSRMSSameLayer[thisPair];
          auto canv = c_RMSRMSSameLayer[thisPair];
	  canv->cd();
          gStyle->SetOptStat(111111);
          hist->Draw(); //fill with the MPV value in the hist of corresponding eta
	  hist->Write();
	  canv->Write();
	  if(countPage==1) {
	    canv->Print("RMSRMSSameLayer.pdf[");     // Opens output file for multipage
	    canv->Print("RMSRMSSameLayer.pdf");     // First page with one histogram
	  }
	  else if (countPage==RMSRMSSameLayer.size()) {
	    canv->Print("RMSRMSSameLayer.pdf");     // First page with one histogram
	    canv->Print("RMSRMSSameLayer.pdf]");   // Finished; close the multipage file
	  }
	  else
	    canv->Print("RMSRMSSameLayer.pdf");     // First page with one histogram
	}

	countPage=0;
	for (auto it=x_eta_rms.begin(); it!=x_eta_rms.end(); it++)
	{
	  countPage++;
          std::tuple thisPair = it->first;
          int isEC = std::get<0>(it->first);
          int layer = std::get<1>(it->first);
          std::tuple thisSinglet = make_tuple(isEC);

	  if (RMSRMSvsEta.count(thisPair)<1)
	  {
	    TString titleIsEc, titleLayer, thisTitle;
	    if (c_RMSRMSvsEta.count(thisSinglet)<1)
	    {
	      if (isEC==0) titleIsEc="Barrel";
	      else if (isEC<0) titleIsEc="ECm2";
	      else if (isEC>0) titleIsEc="EC2";
              thisTitle.Form("c_RMSRMSvsEta_%s", titleIsEc.Data());
	      c_RMSRMSvsEta[thisSinglet] = new TCanvas(thisTitle, thisTitle);
	    }
            formTitle(titleLayer, isEC, layer);
	    RMSRMSvsEta[thisPair] = new TGraph(x_eta_rms[thisPair].size(), &(x_eta_rms[thisPair][0]), &(y_rms_rms[thisPair][0])); 
            thisTitle.Form("RMSRMSvsEta_%s", titleLayer.Data());
	    RMSRMSvsEta[thisPair]->SetTitle(thisTitle);
	    RMSRMSvsEta[thisPair]->GetXaxis()->SetTitle("module #eta");
	    RMSRMSvsEta[thisPair]->GetYaxis()->SetTitle("RMSRMS_{#eta}");
	  }
          auto canv = c_RMSRMSvsEta[thisSinglet];
          auto graph = RMSRMSvsEta[thisPair];
          graph->SetMarkerColor(colors[countPage]);
          graph->SetLineColor(colors[countPage]);
          graph->SetMarkerStyle(21);
	  canv->cd();
	  canv->SetGrid();
	  if (canv->GetListOfPrimitives()->First() == 0)
	  {
 	    graph->Draw("ALP");
	  }
	  else
	  {
 	    graph->Draw("LP");
	  }
	}

	countPage=0;
	for (auto it=c_RMSRMSvsEta.begin(); it!=c_RMSRMSvsEta.end(); it++)
	{
	  countPage++;
	  auto canv = it->second;
	  canv->BuildLegend();
	  canv->Write();
	  if(countPage==1) {
	    canv->Print("RMSRMSvsEta.pdf[");     // Opens output file for multipage
	    canv->Print("RMSRMSvsEta.pdf");     // First page with one histogram
	  }
	  else if (countPage==c_RMSRMSvsEta.size()) {
	    canv->Print("RMSRMSvsEta.pdf");     // First page with one histogram
	    canv->Print("RMSRMSvsEta.pdf]");   // Finished; close the multipage file
	  }
	  else
	    canv->Print("RMSRMSvsEta.pdf");     // First page with one histogram
	}


   countPage=0;
   for (auto it=MPVvsRMS.begin(); it!=MPVvsRMS.end(); it++)
   {
      countPage++;
      auto thisTripletEta = it->first;
      auto canvas = c_MPVvsRMS[thisTripletEta];
      canvas->cd();
      auto hist = MPVvsRMS[thisTripletEta];
      hist->Draw("COLZ");

//      auto ps = (TPaveStats *)hist->GetListOfFunctions()->FindObject("title");
//      ps->SetX1NDC(0.15); ps->SetX2NDC(0.55); canvas->Modified(); canvas->Update();




      gStyle->SetOptStat(1111111);
      gStyle->SetStatX(0.3);
      MPVvsRMS[thisTripletEta]->Write();
      c_MPVvsRMS[thisTripletEta]->Write();
	  if(countPage==1) {
	    c_MPVvsRMS[thisTripletEta]->Print("MPVvsRMS.pdf[");     // Opens output file for multipage
	    c_MPVvsRMS[thisTripletEta]->Print("MPVvsRMS.pdf");     // First page with one histogram
	  }
	  if (countPage==MPVSameEta.size()) {
	    c_MPVvsRMS[thisTripletEta]->Print("MPVvsRMS.pdf");     // First page with one histogram
	    c_MPVvsRMS[thisTripletEta]->Print("MPVvsRMS.pdf]");   // Finished; close the multipage file
	  }
	  if (countPage<MPVSameEta.size() && countPage>1)
	    c_MPVvsRMS[thisTripletEta]->Print("MPVvsRMS.pdf");     // First page with one histogram
   }



   myOutFile->Close();

	printOutliers();
}//step3.C



void initHistograms(int isEC, int layer, int nbinPhi, int minPhi, int  maxPhi, int nbinEta, int minEta, int maxEta) {
  std::tuple thisPair = make_tuple(isEC,layer);
  TString plotName;
  formTitle(plotName, isEC, layer);

  std::cout << "Initializing TH2F MPV" << plotName << std::endl;
  MPV[thisPair] = new TH2F("MPV_"+plotName, "MPV_"+plotName,  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);
  MPVerr[thisPair] = new TH2F("MPVerr_"+plotName, "MPVerr_"+plotName,  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);
  entries[thisPair] = new TH2I("entries_"+plotName, "entries_"+plotName,  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);
  redChiSquare[thisPair] = new TH2F("redChi_"+plotName, "redChi_"+plotName,  nbinPhi, minPhi, maxPhi,  nbinEta, minEta, maxEta);

  MPV[thisPair]->GetXaxis()->SetTitle("Phi");
  MPV[thisPair]->GetYaxis()->SetTitle("Eta");
  MPV[thisPair]->GetZaxis()->SetTitle("MPV");

  MPV[thisPair]->GetXaxis()->SetTitle("Phi");
  MPV[thisPair]->GetYaxis()->SetTitle("Eta");
  MPV[thisPair]->GetZaxis()->SetTitle("MPVerr");

  entries[thisPair]->GetXaxis()->SetTitle("Phi");
  entries[thisPair]->GetYaxis()->SetTitle("Eta");
  entries[thisPair]->GetZaxis()->SetTitle("entries");

  redChiSquare[thisPair]->GetXaxis()->SetTitle("Phi");
  redChiSquare[thisPair]->GetYaxis()->SetTitle("Eta");
  redChiSquare[thisPair]->GetZaxis()->SetTitle("chisquare/NdoF");

	   std::cout << plotName << ", minPhi " << minPhi << ", maxPhi " << maxPhi << ", nbinPhi " << nbinPhi << std::endl; 
	   std::cout << plotName << ", minEta " << minEta << ", maxEta " << maxEta << ", nbinEta " << nbinEta << std::endl; 
}




