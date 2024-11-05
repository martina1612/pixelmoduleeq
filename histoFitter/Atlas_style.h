#include <TROOT.h>
#include <TGraph.h>
#include <TStyle.h>


void ATLAS_LABEL(Double_t x,Double_t y,Color_t color=1) ;

void Preliminary_LABEL(Double_t x,Double_t y,Color_t color=1)  ;

void myText(Double_t x,Double_t y,Color_t color,char *text) ;

void AtlasStyle() ; 

void ColorPalette() ; 

void GraphStyle(TGraph *iv, TGraph *power, Color_t color, int style, int size);
