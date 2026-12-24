// License: MIT with Commons Clause (free to use and modify, not to sell), see LICENSE
// Pati, Copyright (C) 2026 Doğucan Ali Aslantürk (W3RDD)
#pragma once
enum { pX, pY, pTouch, pHold, pRise, pLength, pCurve, pTexture, pPulse, pSpace, pOutput,
       pAx, pAy, pBx, pBy, pLayer, // pLayer is only heard in Pati FX
       oX, oY, oLevel, kParamCount };
struct ParamDef { const char *name, *symbol; float def, min, max; int kind; }; // 0 float 1 bool 2 int 3 output
static const ParamDef kParams[kParamCount] = {
  {"Pad X","x",.08f,0,1,0},{"Pad Y","y",.5f,0,1,0},{"Pad Touch","touch",0,0,1,1},{"Hold","hold",0,0,1,1},
  {"Rise","rise",0,0,1,1},{"Length","length",3,0,6,2},{"Curve","curve",.35f,-1,1,0},
  {"Texture","texture",.35f,0,1,0},{"Pulse","pulse",0,0,1,0},{"Space","space",.25f,0,1,0},{"Output","output",0,-24,12,0},
  {"A X","ax",.05f,0,1,0},{"A Y","ay",.2f,0,1,0},{"B X","bx",.95f,0,1,0},{"B Y","by",.9f,0,1,0},
  {"Layer","layer",.5f,0,1,0},
  {"Position X","posx",0,0,1,3},{"Position Y","posy",0,0,1,3},{"Level","level",0,0,1,3}};
static const float kBars[7] = {.5f,1,2,4,8,16,32};
static const char* const kBarNames[7] = {"1/2","1","2","4","8","16","32"};
