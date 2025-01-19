#include "Atlas_style.h"
#include <TColor.h>
#include <TLatex.h>
#include <TROOT.h>
#include <TStyle.h>
#include <fstream>
#include <iostream>


using namespace std ; 


void ATLAS_LABEL(Double_t x,Double_t y,Color_t color) {
  color = 1 ; 
  TLatex l; //l.SetTextAlign(12); l.SetTextSize(tsize); 
  l.SetNDC();
  l.SetTextFont(72);
  l.SetTextColor(color);
  l.DrawLatex(x,y,"ATLAS");
  TLatex l1 ;
  l.SetNDC();
  l.SetTextFont(42);
  l.SetTextColor(color);
  l.DrawLatex(x+0.1,y,"Preliminary");
}

void Preliminary_LABEL(Double_t x,Double_t y,Color_t color) {
  color = 1 ; 
  TLatex l; //l.SetTextAlign(12); l.SetTextSize(tsize); 
  l.SetNDC();
  l.SetTextFont(62);
  l.SetTextColor(color);
  l.DrawLatex(x,y,"Preliminary");
}

void myText(Double_t x,Double_t y,Color_t color,char *text) {

  //Double_t tsize=0.05;
  TLatex l; //l.SetTextAlign(12); l.SetTextSize(tsize); 
  l.SetNDC();
  l.SetTextColor(color);
  l.DrawLatex(x,y,text);
}

void AtlasStyle() {

//std::cout << "Applying ATLAS style settings..n" << std::endl ;

  TStyle *atlasStyle = new TStyle("ATLAS","Atlas style");

  // use plain black on white colors
  Int_t icol=0; // WHITE
  atlasStyle->SetFrameBorderMode(icol);
  atlasStyle->SetFrameFillColor(icol);
  atlasStyle->SetCanvasBorderMode(icol);
  atlasStyle->SetCanvasColor(icol);
  atlasStyle->SetPadBorderMode(icol);
  atlasStyle->SetPadColor(icol);
  atlasStyle->SetStatColor(icol);
  //atlasStyle->SetFillColor(icol); // don't use: white fill color floa *all* objects

  // set the paper & margin sizes
  atlasStyle->SetPaperSize(20,26);
  atlasStyle->SetPadTopMargin(0.05); 
  //  atlasStyle->SetPadRightMargin(0.15);
    atlasStyle->SetPadRightMargin(0.15);
    //  atlasStyle->SetPadBottomMargin(0.16); 
  atlasStyle->SetPadBottomMargin(0.12); 
  atlasStyle->SetPadLeftMargin(0.12);

  // use large fonts
  //Int_t font=72; // Helvetica italics
  Int_t font=42; // Helvetica
  Double_t tsize=0.04;
  atlasStyle->SetTextFont(font);

  atlasStyle->SetTextSize(tsize);
  atlasStyle->SetLabelFont(font,"x");
  atlasStyle->SetTitleFont(font,"x");
  atlasStyle->SetLabelFont(font,"y");
  atlasStyle->SetTitleFont(font,"y");
  atlasStyle->SetLabelFont(font,"z");
  atlasStyle->SetTitleFont(font,"z");
  
  atlasStyle->SetLabelSize(tsize,"x");
  atlasStyle->SetTitleSize(tsize,"x");
  atlasStyle->SetTitleOffset(1,"y");
  atlasStyle->SetLabelSize(tsize,"y");
  atlasStyle->SetTitleSize(tsize,"y");
  atlasStyle->SetLabelSize(tsize,"z");
  atlasStyle->SetTitleSize(tsize,"z");

  // use bold lines and markers
  atlasStyle->SetMarkerStyle(20);
  atlasStyle->SetMarkerSize(0.8);
  atlasStyle->SetHistLineWidth(2.);
  atlasStyle->SetLineStyleString(2,"[12 12]"); // postscript dashes

  // get rid of X error bars and y error bar caps
  //atlasStyle->SetErrorX(0.001);

  // do not display any of the standard histogram decorations
  //atlasStyle->SetOptTitle(0);
  //atlasStyle->SetOptStat(1111);
  //atlasStyle->SetOptStat(0);
  //atlasStyle->SetOptFit(1111);
  //atlasStyle->SetOptFit(0);

  // put tick marks on top and RHS of plots
  atlasStyle->SetPadTickX(1);
  atlasStyle->SetPadTickY(1);

  // reset plain style
  //gROOT->SetStyle("Plain");

  gROOT->SetStyle("ATLAS");
  gROOT->ForceStyle();

}

void ColorPalette(){

  gStyle->SetPalette(1,0);
  //gStyle->SetOptLogz(1);
  //gStyle->SetOptStat(10);

  const Int_t NRGBs = 5;
  const Int_t NCont = 20;
  Double_t stops[NRGBs] = { 0.00, 0.34, 0.61, 0.84, 1.00 };
  Double_t red[NRGBs]   = { 0.00, 0.00, 0.87, 1.00, 0.51 };
  Double_t green[NRGBs] = { 0.00, 0.81, 1.00, 0.20, 0.00 };
  Double_t blue[NRGBs]  = { 0.51, 1.00, 0.12, 0.00, 0.00 };
  TColor::CreateGradientColorTable(NRGBs, stops, red, green, blue, NCont);
  gStyle->SetNumberContours(NCont);


}

void GraphStyle(TGraph *iv, TGraph *power, Color_t color, int Style, int Size){
  iv->SetMarkerColor(color) ;
  iv->SetMarkerStyle(Style) ;
  iv->SetMarkerSize(Size);
  power->SetMarkerColor(color) ;
  power->SetMarkerStyle(Style) ;
  power->SetMarkerSize(Size);
}

