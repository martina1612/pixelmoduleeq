#include "TFile.h"
#include "TH1F.h"
#include "TTreeReader.h"
#include "TTreeReaderValue.h"
#include "TString.h"
#include <vector>
#include <iostream>
#include <fstream>

int ENTRIES_CUT = 2000;
float REDCHI_MAX_CUT = 20;
float REDCHI_MIN_CUT = 0.1;

std::vector<std::string> names;
std::map<std::tuple<int,int,int,int>,TH1F*> dEdxModule; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]
std::map<std::tuple<int,int,int,int>,TH1F*> dEdxModule_rebin; //dEdxModule[IsEndcap][hitLayer][modulePhi][moduleEta]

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
    std::cout << "isEndcap " << isEC << ", layer " << layer << std::endl; 
    std::cout << "phi\tangle" << std::endl;
    int i=0;
    for (auto el=phiVector[thisPair].begin(); el!=phiVector[thisPair].end(); el++)
    {
      std::tuple thisTriplet = make_tuple(isEC, layer, *el);
      std::cout << *el << "\t" << phiToAngle[thisTriplet] << std::endl;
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


void step3(TString type)
{
        inputfile.Form("step2_%s.root", type.Data());
	loadMap(type);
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

    TCanvas *c2 = new TCanvas("Barrel_L1","Barrel_L1",200,10,600,480);
    TCanvas *c2_r = new TCanvas("Barrel_L1_rebin","Barrel_L1_rebin",200,10,600,480);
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
    TCanvas *c3 = new TCanvas("Barrel_L2","Barrel_L2",200,10,600,480);
    c3->cd();
    c3->SetGrid(1,1);
    TCanvas *c3_r = new TCanvas("Barrel_L2_rebin","Barrel_L2_rebin",200,10,600,480);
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
    TCanvas *c4 = new TCanvas("Barrel_L0","Barrel_L0",200,10,600,480);
    c4->cd();
    c4->SetGrid(1,1);
    TCanvas *c4_r = new TCanvas("Barrel_L0_rebin","Barrel_L0_rebin",200,10,600,480);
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
    TCanvas *c5 = new TCanvas("Barrel_IBL","Barrel_IBL",200,10,600,480);
    c5->cd();
    c5->SetGrid(1,1);
    TCanvas *c5_r = new TCanvas("Barrel_IBL_rebin","Barrel_IBL_rebin",200,10,600,480);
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

    TCanvas *C2 = new TCanvas("Barrel_L1","Barrel_L1",200,10,600,480);
    TCanvas *C2_r = new TCanvas("Barrel_L1_rebin","Barrel_L1_rebin",200,10,600,480);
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
    TCanvas *C3 = new TCanvas("Barrel_L2","Barrel_L2",200,10,600,480);
    C3->cd();
    C3->SetGrid(1,1);
    TCanvas *C3_r = new TCanvas("Barrel_L2_rebin","Barrel_L2_rebin",200,10,600,480);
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
    TCanvas *C4 = new TCanvas("Barrel_L0","Barrel_L0",200,10,600,480);
    C4->cd();
    C4->SetGrid(1,1);
    TCanvas *C4_r = new TCanvas("Barrel_L0_rebin","Barrel_L0_rebin",200,10,600,480);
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
    TCanvas *C5 = new TCanvas("Barrel_IBL","Barrel_IBL",200,10,600,480);
    C5->cd();
    C5->SetGrid(1,1);
    TCanvas *C5_r = new TCanvas("Barrel_IBL_rebin","Barrel_IBL_rebin",200,10,600,480);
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
      count++;
	  //  std::cout << count << std::endl;
      //if ( (count%5) != 0 ) continue;
      //if (!contains({0,7,4,11},count)) continue;
      if (!contains({-6,-5,-4,-3,-2,-1,0,1,2,3,4,5,},eta)) continue;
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
   myOutFile->Close();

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




