//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Thu Oct 10 10:26:09 2024 by ROOT version 6.32.06
// from TChain ClusterPixelTree/
//////////////////////////////////////////////////////////

#ifndef pixelClusterNtuple_h
#define pixelClusterNtuple_h

#include <TROOT.h>
#include <TChain.h>
#include <TFile.h>

// Header file for the classes stored in the TTree if any.
#include <vector>
/*
#include "vector"
#include "vector"
#include "vector"
*/

using namespace std; 

class pixelClusterNtuple {
  
public :
   TTree          *fChain;   //!pointer to the analyzed TTree or TChain
   Int_t           fCurrent; //!current Tree number in a TChain

// Fixed size dimensions of array or collections stored in the TTree if any.

   // Declaration of leaf types
   Int_t           eventNumber;
   Int_t           runNumber;
   Float_t         mu;
   vector<float>   *track_phi;
   vector<float>   *track_d0;
   vector<float>   *track_eta;
   vector<float>   *track_theta;
   vector<float>   *track_z0;
   vector<float>   *track_pt;
   vector<float>   *track_p;
   vector<float>   *track_qOverP;
   vector<float>   *track_m;
   vector<float>   *track_chiSquared;
   vector<float>   *track_numberDoF;
   vector<float>   *track_isoPt30;
   vector<float>   *track_isoPt20;
   vector<unsigned char> *track_nPixelSharedHits;
   vector<unsigned char> *track_nPixelSplitHits;
   vector<float>   *track_nPixeldEdx;
   vector<unsigned char> *track_nOfContribPixelLayers;
   vector<unsigned char> *track_nUsedHitsdEdx;
   vector<unsigned char> *track_nOfIBLOverflowsdEdx;
   vector<unsigned char> *track_nPixelHits;
   vector<unsigned char> *track_nSCTHits;
   vector<unsigned char> *track_nTRTHits;
   vector<bool>    *track_muonMatched;
   vector<unsigned long> *clusters_on_track_ID;
   vector<vector<float> > *clus_on_trk_charge;
   vector<vector<float> > *clus_on_trk_localPhi;
   vector<vector<float> > *clus_on_trk_localTheta;
   vector<vector<float> > *clus_on_trk_localX;
   vector<vector<float> > *clus_on_trk_localY;
   vector<vector<int> > *clus_on_trk_bec;
   vector<vector<int> > *clus_on_trk_layer;
   vector<vector<int> > *clus_on_trk_phi_module;
   vector<vector<int> > *clus_on_trk_eta_module;
   vector<vector<int> > *clus_on_trk_sizePhi;
   vector<vector<int> > *clus_on_trk_sizeZ;
   vector<vector<int> > *clus_on_trk_size;
   vector<vector<float> > *clus_on_trk_dEdx;

   // List of branches
   TBranch        *b_eventNumber;   //!
   TBranch        *b_runNumber;   //!
   TBranch        *b_mu;   //!
   TBranch        *b_track_phi;   //!
   TBranch        *b_track_d0;   //!
   TBranch        *b_track_eta;   //!
   TBranch        *b_track_theta;   //!
   TBranch        *b_track_z0;   //!
   TBranch        *b_track_pt;   //!
   TBranch        *b_track_p;   //!
   TBranch        *b_track_qOverP;   //!
   TBranch        *b_track_m;   //!
   TBranch        *b_track_chiSquared;   //!
   TBranch        *b_track_numberDoF;   //!
   TBranch        *b_track_isoPt30;   //!
   TBranch        *b_track_isoPt20;   //!
   TBranch        *b_track_nPixelSharedHits;   //!
   TBranch        *b_track_nPixelSplitHits;   //!
   TBranch        *b_track_nPixeldEdx;   //!
   TBranch        *b_track_nOfContribPixelLayers;   //!
   TBranch        *b_track_nUsedHitsdEdx;   //!
   TBranch        *b_track_nOfIBLOverflowsdEdx;   //!
   TBranch        *b_track_nPixelHits;   //!
   TBranch        *b_track_nSCTHits;   //!
   TBranch        *b_track_nTRTHits;   //!
   TBranch        *b_track_muonMatched;   //!
   TBranch        *b_clusters_on_track_ID;   //!
   TBranch        *b_clus_on_trk_charge;   //!
   TBranch        *b_clus_on_trk_localPhi;   //!
   TBranch        *b_clus_on_trk_localTheta;   //!
   TBranch        *b_clus_on_trk_localX;   //!
   TBranch        *b_clus_on_trk_localY;   //!
   TBranch        *b_clus_on_trk_bec;   //!
   TBranch        *b_clus_on_trk_layer;   //!
   TBranch        *b_clus_on_trk_phi_module;   //!
   TBranch        *b_clus_on_trk_eta_module;   //!
   TBranch        *b_clus_on_trk_sizePhi;   //!
   TBranch        *b_clus_on_trk_sizeZ;   //!
   TBranch        *b_clus_on_trk_size;   //!
   TBranch        *b_clus_on_trk_dEdx;   //!

   pixelClusterNtuple(TTree *tree=0);
   virtual ~pixelClusterNtuple();
   virtual Int_t    Cut(Long64_t entry);
   virtual Int_t    GetEntry(Long64_t entry);
   virtual Long64_t LoadTree(Long64_t entry);
   virtual void     Init(TTree *tree);
   virtual void     Loop();
   virtual bool     Notify();
   virtual void     Show(Long64_t entry = -1);
};

#endif

#ifdef pixelClusterNtuple_cxx
pixelClusterNtuple::pixelClusterNtuple(TTree *tree) : fChain(0) 
{
// if parameter tree is not specified (or zero), connect the file
// used to generate this class and read the Tree.
   if (tree == 0) {

#ifdef SINGLE_TREE
      // The following code should be used if you want this class to access
      // a single tree instead of a chain
      TFile *f = (TFile*)gROOT->GetListOfFiles()->FindObject("Memory Directory");
      if (!f || !f->IsOpen()) {
         f = new TFile("Memory Directory");
      }
      f->GetObject("ClusterPixelTree",tree);

#else // SINGLE_TREE

      // The following code should be used if you want this class to access a chain
      // of trees.
      TChain * chain = new TChain("ClusterPixelTree","");
      chain->Add("/eos/user/s/sravera/2024/dEdx/datasets/user.dario.data15_13TeV.00276262.physics_Main.merge.DAOD_IDTIDE.r13286_p4984_gta87.v00_pixelClusterNtuple.root/user.dario.41520702._000001.pixelClusterNtuple.root/ClusterPixelTree");
      //chain->Add("pippo.root/ClusterPixelTree");
      tree = chain;
#endif // SINGLE_TREE

   }
   Init(tree);
}

pixelClusterNtuple::~pixelClusterNtuple()
{
   if (!fChain) return;
   delete fChain->GetCurrentFile();
}

Int_t pixelClusterNtuple::GetEntry(Long64_t entry)
{
// Read contents of entry.
   if (!fChain) return 0;
   return fChain->GetEntry(entry);
}
Long64_t pixelClusterNtuple::LoadTree(Long64_t entry)
{
// Set the environment to read one entry
   if (!fChain) return -5;
   Long64_t centry = fChain->LoadTree(entry);
   if (centry < 0) return centry;
   if (fChain->GetTreeNumber() != fCurrent) {
      fCurrent = fChain->GetTreeNumber();
      Notify();
   }
   return centry;
}

void pixelClusterNtuple::Init(TTree *tree)
{
   // The Init() function is called when the selector needs to initialize
   // a new tree or chain. Typically here the branch addresses and branch
   // pointers of the tree will be set.
   // It is normally not necessary to make changes to the generated
   // code, but the routine can be extended by the user if needed.
   // Init() will be called many times when running on PROOF
   // (once per file to be processed).

   // Set object pointer
   track_phi = 0;
   track_d0 = 0;
   track_eta = 0;
   track_theta = 0;
   track_z0 = 0;
   track_pt = 0;
   track_p = 0;
   track_qOverP = 0;
   track_m = 0;
   track_chiSquared = 0;
   track_numberDoF = 0;
   track_isoPt30 = 0;
   track_isoPt20 = 0;
   track_nPixelSharedHits = 0;
   track_nPixelSplitHits = 0;
   track_nPixeldEdx = 0;
   track_nOfContribPixelLayers = 0;
   track_nUsedHitsdEdx = 0;
   track_nOfIBLOverflowsdEdx = 0;
   track_nPixelHits = 0;
   track_nSCTHits = 0;
   track_nTRTHits = 0;
   track_muonMatched = 0;
   clusters_on_track_ID = 0;
   clus_on_trk_charge = 0;
   clus_on_trk_localPhi = 0;
   clus_on_trk_localTheta = 0;
   clus_on_trk_localX = 0;
   clus_on_trk_localY = 0;
   clus_on_trk_bec = 0;
   clus_on_trk_layer = 0;
   clus_on_trk_phi_module = 0;
   clus_on_trk_eta_module = 0;
   clus_on_trk_sizePhi = 0;
   clus_on_trk_sizeZ = 0;
   clus_on_trk_size = 0;
   clus_on_trk_dEdx = 0;
   // Set branch addresses and branch pointers
   if (!tree) return;
   fChain = tree;
   fCurrent = -1;
   fChain->SetMakeClass(1);

   fChain->SetBranchAddress("eventNumber", &eventNumber, &b_eventNumber);
   fChain->SetBranchAddress("runNumber", &runNumber, &b_runNumber);
   fChain->SetBranchAddress("mu", &mu, &b_mu);
   fChain->SetBranchAddress("track_phi", &track_phi, &b_track_phi);
   fChain->SetBranchAddress("track_d0", &track_d0, &b_track_d0);
   fChain->SetBranchAddress("track_eta", &track_eta, &b_track_eta);
   fChain->SetBranchAddress("track_theta", &track_theta, &b_track_theta);
   fChain->SetBranchAddress("track_z0", &track_z0, &b_track_z0);
   fChain->SetBranchAddress("track_pt", &track_pt, &b_track_pt);
   fChain->SetBranchAddress("track_p", &track_p, &b_track_p);
   fChain->SetBranchAddress("track_qOverP", &track_qOverP, &b_track_qOverP);
   fChain->SetBranchAddress("track_m", &track_m, &b_track_m);
   fChain->SetBranchAddress("track_chiSquared", &track_chiSquared, &b_track_chiSquared);
   fChain->SetBranchAddress("track_numberDoF", &track_numberDoF, &b_track_numberDoF);
   fChain->SetBranchAddress("track_isoPt30", &track_isoPt30, &b_track_isoPt30);
   fChain->SetBranchAddress("track_isoPt20", &track_isoPt20, &b_track_isoPt20);
   fChain->SetBranchAddress("track_nPixelSharedHits", &track_nPixelSharedHits, &b_track_nPixelSharedHits);
   fChain->SetBranchAddress("track_nPixelSplitHits", &track_nPixelSplitHits, &b_track_nPixelSplitHits);
   fChain->SetBranchAddress("track_nPixeldEdx", &track_nPixeldEdx, &b_track_nPixeldEdx);
   fChain->SetBranchAddress("track_nOfContribPixelLayers", &track_nOfContribPixelLayers, &b_track_nOfContribPixelLayers);
   fChain->SetBranchAddress("track_nUsedHitsdEdx", &track_nUsedHitsdEdx, &b_track_nUsedHitsdEdx);
   fChain->SetBranchAddress("track_nOfIBLOverflowsdEdx", &track_nOfIBLOverflowsdEdx, &b_track_nOfIBLOverflowsdEdx);
   fChain->SetBranchAddress("track_nPixelHits", &track_nPixelHits, &b_track_nPixelHits);
   fChain->SetBranchAddress("track_nSCTHits", &track_nSCTHits, &b_track_nSCTHits);
   fChain->SetBranchAddress("track_nTRTHits", &track_nTRTHits, &b_track_nTRTHits);
   fChain->SetBranchAddress("track_muonMatched", &track_muonMatched, &b_track_muonMatched);
   fChain->SetBranchAddress("clusters_on_track_ID", &clusters_on_track_ID, &b_clusters_on_track_ID);
   fChain->SetBranchAddress("clus_on_trk_charge", &clus_on_trk_charge, &b_clus_on_trk_charge);
   fChain->SetBranchAddress("clus_on_trk_localPhi", &clus_on_trk_localPhi, &b_clus_on_trk_localPhi);
   fChain->SetBranchAddress("clus_on_trk_localTheta", &clus_on_trk_localTheta, &b_clus_on_trk_localTheta);
   fChain->SetBranchAddress("clus_on_trk_localX", &clus_on_trk_localX, &b_clus_on_trk_localX);
   fChain->SetBranchAddress("clus_on_trk_localY", &clus_on_trk_localY, &b_clus_on_trk_localY);
   fChain->SetBranchAddress("clus_on_trk_bec", &clus_on_trk_bec, &b_clus_on_trk_bec);
   fChain->SetBranchAddress("clus_on_trk_layer", &clus_on_trk_layer, &b_clus_on_trk_layer);
   fChain->SetBranchAddress("clus_on_trk_phi_module", &clus_on_trk_phi_module, &b_clus_on_trk_phi_module);
   fChain->SetBranchAddress("clus_on_trk_eta_module", &clus_on_trk_eta_module, &b_clus_on_trk_eta_module);
   fChain->SetBranchAddress("clus_on_trk_sizePhi", &clus_on_trk_sizePhi, &b_clus_on_trk_sizePhi);
   fChain->SetBranchAddress("clus_on_trk_sizeZ", &clus_on_trk_sizeZ, &b_clus_on_trk_sizeZ);
   fChain->SetBranchAddress("clus_on_trk_size", &clus_on_trk_size, &b_clus_on_trk_size);
   fChain->SetBranchAddress("clus_on_trk_dEdx", &clus_on_trk_dEdx, &b_clus_on_trk_dEdx);
   Notify();
}

bool pixelClusterNtuple::Notify()
{
   // The Notify() function is called when a new file is opened. This
   // can be either for a new TTree in a TChain or when when a new TTree
   // is started when using PROOF. It is normally not necessary to make changes
   // to the generated code, but the routine can be extended by the
   // user if needed. The return value is currently not used.

   return true;
}

void pixelClusterNtuple::Show(Long64_t entry)
{
// Print contents of entry.
// If entry is not specified, print current entry
   if (!fChain) return;
   fChain->Show(entry);
}
Int_t pixelClusterNtuple::Cut(Long64_t entry)
{
// This function may be called from Loop.
// returns  1 if entry is accepted.
// returns -1 otherwise.
   return 1;
}
#endif // #ifdef pixelClusterNtuple_cxx
