// License: MIT with Commons Clause (free to use and modify, not to sell), see LICENSE
// Pati, Copyright (C) 2026 Doğucan Ali Aslantürk (W3RDD)
#pragma once
// Pati sound engine. No framework dependencies, so it can be tested offline.
#include "Params.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

struct SVF { // zero-delay state variable filter
  float s1=0,s2=0,lp=0,bp=0,hp=0;
  inline void run(float v,float g,float k,float a1){
    hp=(v-(k+g)*s1-s2)*a1; const float v1=g*hp; bp=v1+s1; s1=bp+v1;
    const float v2=g*bp; lp=v2+s2; s2=lp+v2; }
  void reset(){ s1=s2=lp=bp=hp=0; }
};

struct Reverb { // 8 line feedback delay network
  std::vector<float> d[8]; int p[8]={}; float lp[8]={}, g[8]={}, damp=.4f;
  void init(double sr){ static const float ms[8]={31.3f,37.9f,43.7f,49.1f,58.3f,67.9f,75.1f,86.7f};
    for(int i=0;i<8;i++){ d[i].assign(std::max(8,(int)(ms[i]*sr/1000)),0.f); p[i]=0; lp[i]=0;
      g[i]=std::pow(10.f,-3.f*ms[i]/1000.f/3.2f);} damp=1.f-std::exp(-2.f*3.14159265f*7000.f/(float)sr); }
  inline void run(float l,float r,float&ol,float&or_){
    float o[8],sum=0; for(int i=0;i<8;i++){ lp[i]+=damp*(d[i][p[i]]-lp[i]); o[i]=lp[i]*g[i]; sum+=o[i]; }
    sum*=.25f; for(int i=0;i<8;i++){ d[i][p[i]]=((i&1)?r:l)*((i&2)?-1.f:1.f)+o[i]-sum+1e-18f; if(++p[i]>=(int)d[i].size())p[i]=0; }
    ol=(o[0]-o[2]+o[4]-o[6])*.5f; or_=(o[1]-o[3]+o[5]-o[7])*.5f; }
};

class Engine {
public:
  float p[kParamCount];
  float posX=0,posY=0,level=0; bool autoOn=false;
  Engine(){ for(int i=0;i<kParamCount;i++) p[i]=kParams[i].def; init(48000); }

  void init(double rate){ sr=(float)rate; rev.init(rate); reset(); }
  void reset(){ for(auto&f:flt)f.reset(); for(auto&f:ton)f.reset(); for(auto&f:inf)f.reset(); env=0; wasActive=false; autoOn=false; note=-1; lastRise=p[pRise]>.5f;
    dcx[0]=dcx[1]=dcy[0]=dcy[1]=0; out=db(p[pOutput]); tex=p[pTexture]; pul=p[pPulse]; spc=p[pSpace]; lay=p[pLayer]; gate=1; cnt=0; rev.init(sr); }

  void noteOn(int n){ note=n; tune(n); startAuto(); }
  void noteOff(int n){ if(n==note){ note=-1; if(autoOn&&byNote) autoOn=false; } }
  void allOff(){ note=-1; autoOn=false; }

  // bpm / beatsPerBar come from the host. fx: filter the input instead of only generating.
  void process(const float*const*in,float*const*o,int n,double bpm,double beatsPerBar,bool fx){
    const bool r=p[pRise]>.5f;
    if(r&&!lastRise){ if(autoOn) autoOn=false; else { startAuto(); byNote=false; } }
    lastRise=r;
    const double beatInc=bpm/60.0/sr;
    const double lenBeats=kBars[std::clamp((int)std::lround(p[pLength]),0,6)]*beatsPerBar;
    const float cv=p[pCurve], ex=std::pow(2.f,cv*2.f); // -1 fast start .. +1 late build
    const float kS=1.f-std::exp(-1.f/(.012f*sr)), kK=1.f-std::exp(-1.f/(.02f*sr));
    const float atk=1.f-std::exp(-1.f/(.006f*sr)), relTouch=1.f-std::exp(-1.f/(.05f*sr)), relAuto=1.f-std::exp(-1.f/(.004f*sr));
    const float gk=1.f-std::exp(-1.f/(.0025f*sr)), outT=db(p[pOutput]);
    const bool touch=p[pTouch]>.5f, hold=p[pHold]>.5f;
    if(touch&&autoOn) autoOn=false; // the finger always wins
    for(int i=0;i<n;i++){
      if(autoOn){ prog+=beatInc/lenBeats; if(prog>=1.0){ autoOn=false; endedAuto=true; } }
      const bool active=touch||hold||autoOn;
      float tx=sx,ty=sy;
      if(autoOn){ const float t=std::pow((float)prog,ex); tx=p[pAx]+(p[pBx]-p[pAx])*t; ty=p[pAy]+(p[pBy]-p[pAy])*t; }
      else if(active){ tx=p[pX]; ty=p[pY]; }
      if(active&&!wasActive){ if(env<.02f){ sx=tx; sy=ty; cnt=0; } beats=0; endedAuto=false; }
      wasActive=active;
      sx+=kS*(tx-sx); sy+=kS*(ty-sy);
      env+=(active?atk:(endedAuto?relAuto:relTouch))*((active?1.f:0.f)-env);
      out+=kK*(outT-out); tex+=kK*(p[pTexture]-tex); pul+=kK*(p[pPulse]-pul); spc+=kK*(p[pSpace]-spc); lay+=kK*(p[pLayer]-lay);
      if(cnt--<=0){ cnt=7; coeffs(); }

      // pulse: tempo locked, doubles its speed as X climbs (1/4 .. 1/32)
      if(active) beats+=beatInc;
      const double ph=beats*pmul; const float fr=(float)(ph-std::floor(ph));
      gate+=gk*((fr<.55f?1.f:0.f)-gate);
      const float pg=1.f-pul*(1.f-gate);

      // noise, partly shared between channels so it survives mono
      const float nc=rnd(), nl=nc*.6f+rnd()*.8f, nr=nc*.6f+rnd()*.8f;
      // seven detuned saws
      float tl=0,tr=0;
      for(int v=0;v<7;v++){ const float dt=inc*det[v]; float&a=osc[v]; a+=dt; if(a>=1)a-=1;
        float s=2*a-1; if(a<dt){const float t=a/dt; s-=t+t-t*t-1;} else if(a>1-dt){const float t=(a-1)/dt; s-=t*t+t+t+1;}
        tl+=s*(1-pan[v]); tr+=s*pan[v]; }
      float l=nl*nGain*nMix, rr=nr*nGain*nMix;
      flt[0].run(l,g,k,a1); flt[1].run(rr,g,k,a1);
      l=flt[0].bp*k*bpM+flt[0].lp*lpM; rr=flt[1].bp*k*bpM+flt[1].lp*lpM;
      // the tone gets its own low-pass with gentler resonance so it never thins out
      ton[0].run(tl*tGain*tMix,g,tk,ta1); ton[1].run(tr*tGain*tMix,g,tk,ta1);
      l+=ton[0].lp; rr+=ton[1].lp;
      l=std::tanh(l*drive)*lvl; rr=std::tanh(rr*drive)*lvl;
      const float e=env*pg; l*=e; rr*=e;

      float dl=0,dr=0;
      if(fx){
        const float il=in[0][i], ir=in[1][i];
        inf[0].run(il,hg,hk,ha1); inf[1].run(ir,hg,hk,ha1);
        // resonant high-pass on the track itself, opened by touching the pad
        dl=il+(inf[0].hp*hTrim*pg-il)*env; dr=ir+(inf[1].hp*hTrim*pg-ir)*env;
        l*=lay; rr*=lay;
        float wl,wr; rev.run((l+(dl-il*(1-env)))*spc*.6f*env,(rr+(dr-ir*(1-env)))*spc*.6f*env,wl,wr);
        dc(wl,wr); l+=wl; rr+=wr;
        const float og=1+(out-1); o[0][i]=(dl+clip(l))*og; o[1][i]=(dr+clip(rr))*og;
      } else {
        float wl,wr; rev.run(l*spc*.75f,rr*spc*.75f,wl,wr);
        l+=wl; rr+=wr; dc(l,rr);
        o[0][i]=clip(l)*out; o[1][i]=clip(rr)*out;
      }
      meter=std::max(meter*.9996f,std::fabs(o[0][i]));
    }
    posX=sx; posY=sy; level=std::min(1.f,env*(autoOn||touch||hold?1.f:env));
  }
  static float freqAt(float x){ return 110.f*std::pow(2.f,x*7.f); } // 110 Hz .. 14 kHz
  float meter=0;
private:
  static float db(float v){ return std::pow(10.f,v/20.f); }
  static float clip(float v){ const float a=std::fabs(v); return a<.7f?v:std::copysign(.7f+.3f*std::tanh((a-.7f)/.3f),v); }
  void dc(float&l,float&r){ const float R=1.f-125.f/sr; float y=l-dcx[0]+R*dcy[0]; dcx[0]=l; dcy[0]=y; l=y; y=r-dcx[1]+R*dcy[1]; dcx[1]=r; dcy[1]=y; r=y; }
  void startAuto(){ prog=0; autoOn=true; byNote=true; endedAuto=false; beats=0; }
  void tune(int n){ root=440.f*std::pow(2.f,(n-69)/12.f); while(root>=65.f)root*=.5f; while(root<32.4f)root*=2.f; }
  inline float rnd(){ seed^=seed<<13; seed^=seed>>17; seed^=seed<<5; return (float)(int32_t)seed*4.6566e-10f; }
  void coeffs(){
    const float x=std::clamp(sx,0.f,1.f), y=std::clamp(sy,0.f,1.f), pi=3.14159265f;
    const float fc=std::min(freqAt(x),.45f*sr), Q=.75f*std::pow(24.f,y);
    g=std::tan(pi*fc/sr); k=1/Q; a1=1/(1+g*(g+k));
    bpM=.35f+.65f*y; lpM=.8f*(1-y)*(1-.5f*x);
    // keep filtered noise from vanishing when the band is narrow
    nGain=.62f*std::pow(std::min(1.f,(pi/2*fc/Q)/(sr*.5f))+1e-4f,-.42f);
    inc=root*std::pow(2.f,x*5.f)/sr; tGain=.3f; { const float tQ=.8f+2.7f*y; tk=1/tQ; ta1=1/(1+g*(g+tk)); }
    nMix=std::cos(tex*pi/2); tMix=std::sin(tex*pi/2);
    drive=1+1.6f*y; lvl=(.52f+.48f*y)*(.55f+.45f*x)*.75f;
    pmul=(float)(1<<std::min(3,(int)(x*4)));
    const float hf=25.f*std::pow(2.f,x*7.6f), hQ=.7f*std::pow(7.f,y); // 25 Hz .. 4.8 kHz
    hg=std::tan(pi*std::min(hf,.45f*sr)/sr); hk=1/hQ; ha1=1/(1+hg*(hg+hk)); hTrim=1/std::pow(std::max(1.f,hQ),.45f);
  }
  float sr=48000, sx=0,sy=0,env=0,out=1,tex=0,pul=0,spc=0,lay=0,gate=1;
  float g=0,k=1,a1=1,tk=1,ta1=1,bpM=1,lpM=0,nGain=0,tGain=0,nMix=0,tMix=0,drive=1,lvl=0,inc=0,pmul=1,hg=0,hk=1,ha1=1,hTrim=1;
  float root=32.7032f, osc[7]={.1f,.37f,.62f,.88f,.21f,.49f,.74f}, dcx[2],dcy[2];
  const float det[7]={1.f,1.0053f,.9946f,1.0112f,.9887f,1.0191f,.9809f}, pan[7]={.5f,.15f,.85f,.3f,.7f,0.f,1.f};
  double prog=0,beats=0; int cnt=0,note=-1; bool wasActive=false,lastRise=false,byNote=false,endedAuto=false;
  uint32_t seed=0x9E3779B9u; SVF flt[2],ton[2],inf[2]; Reverb rev;
};
