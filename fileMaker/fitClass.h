#include <TH1F.h>
#include <TF1.h>
#include <string>

void histoFit(TH1F* H_dEdx,  TF1* fitFun, std::string funType, double& mpv, double& rms,  int minEntries, double& chi2R);
