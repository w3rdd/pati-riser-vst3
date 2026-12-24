// License: MIT with Commons Clause (free to use and modify, not to sell), see LICENSE
// Pati, Copyright (C) 2026 Doğucan Ali Aslantürk (W3RDD)
#include "DistrhoUI.hpp"
#include "Engine.hpp"
#include "FontMedium.hpp"
#include "FontBold.hpp"
#include "Cat.hpp"
#include <chrono>
#include <cstdio>
START_NAMESPACE_DISTRHO
static constexpr float W=DISTRHO_UI_DEFAULT_WIDTH, H=DISTRHO_UI_DEFAULT_HEIGHT;
struct R { float x,y,w,h; bool in(float a,float b) const { return a>=x&&a<x+w&&b>=y&&b<y+h; } };
static const R kPad{40,190,468,468}, kRiseB{556,190,220,64}, kHoldB{556,262,106,34}, kPathB{670,262,106,34}, kLen{556,328,220,34};
static const Color paper(231,225,211), ink(21,42,49), sea(15,41,49), mute(98,112,112), line(200,193,177), ochre(242,184,75), red(236,84,44);

class PatiUI : public UI {
  float v[kParamCount]; int drag=-1; float lastY=0; bool path=false; double t=0, tTouch=-9; float glow=0; Cat cat{kPad.x+kPad.w/2,kPad.y}; std::chrono::steady_clock::time_point last=std::chrono::steady_clock::now();
  uint lastClick=0; int lastKnob=-1; FontId fm,fb;
  enum { dPad=100,dA,dB,dRise };
  struct Knob { int p; const char* n; float x,y; };
  static const int NK=PATI_FX?6:5;
  const Knob kn[6]={{pTexture,"TEXTURE",593,424},{pPulse,"PULSE",666,424},{pSpace,"SPACE",739,424},
                    {pCurve,"CURVE",PATI_FX?593.f:629.5f,530},{pOutput,"OUTPUT",PATI_FX?739.f:702.5f,530},{pLayer,"LAYER",666,530}};
public:
  PatiUI():UI((uint)(W*1),(uint)(H*1)){
    for(int i=0;i<kParamCount;i++) v[i]=kParams[i].def;
    const double sf=getScaleFactor(); setGeometryConstraints((uint)(W*.7f),(uint)(H*.7f),true,false);
    if(sf>1.01) setSize((uint)(W*sf),(uint)(H*sf));
    fm=createFontFromMemory("m",kFontMedium,sizeof(kFontMedium),false); fb=createFontFromMemory("b",kFontBold,sizeof(kFontBold),false);
  }
protected:
  void parameterChanged(uint32_t i,float x) override { if(i<kParamCount) v[i]=x; repaint(); }
  void uiIdle() override { const auto now=std::chrono::steady_clock::now(); const float dt=std::chrono::duration<float>(now-last).count(); last=now;
    t+=dt; if(v[pTouch]>.5f) tTouch=t; glow+=((drag==dPad?1.f:v[oLevel])-glow)*(1-std::exp(-dt*17)); float x,y; const bool h=point(x,y); cat.update(dt,h,px(x),py(y),y); repaint(); }

  // where the sound is right now: finger first, otherwise whatever the engine plays (RISE, MIDI, automation)
  bool point(float& x,float& y) const { const bool f=drag==dPad, l=v[oLevel]>.02f; x=(f||!l)?v[pX]:v[oX]; y=(f||!l)?v[pY]:v[oY]; return f||l; }
  float sc() const { return std::min(getWidth()/W,getHeight()/H); }
  void set(int i,float x){ x=std::clamp(x,kParams[i].min,kParams[i].max); if(x!=v[i]){ v[i]=x; setParameterValue(i,x); } }
  void one(int i,float x){ editParameter(i,true); set(i,x); editParameter(i,false); }
  void padTo(int ix,int iy,float mx,float my){ set(ix,std::clamp((mx-kPad.x)/kPad.w,0.f,1.f)); set(iy,std::clamp(1-(my-kPad.y)/kPad.h,0.f,1.f)); }
  float px(float x) const { return kPad.x+x*kPad.w; } float py(float y) const { return kPad.y+(1-y)*kPad.h; }

  bool onMouse(const MouseEvent& e) override {
    if(e.button!=1) return false;
    const float mx=e.pos.getX()/sc(), my=e.pos.getY()/sc();
    if(e.press){
      if(kPad.in(mx,my)){
        if(path){ const float da=std::hypot(mx-px(v[pAx]),my-py(v[pAy])), db=std::hypot(mx-px(v[pBx]),my-py(v[pBy])); drag=da<db?dA:dB;
          const int a=drag==dA?pAx:pBx; editParameter(a,true); editParameter(a+1,true); padTo(a,a+1,mx,my); }
        else { drag=dPad; editParameter(pX,true); editParameter(pY,true); editParameter(pTouch,true); padTo(pX,pY,mx,my); set(pTouch,1); }
        return true; }
      if(kRiseB.in(mx,my)){ drag=dRise; editParameter(pRise,true); set(pRise,1); return true; }
      if(kHoldB.in(mx,my)){ one(pHold,v[pHold]>.5f?0:1); return true; }
      if(kPathB.in(mx,my)){ path=!path; return true; }
      if(kLen.in(mx,my)){ one(pLength,std::floor((mx-kLen.x)/kLen.w*7)); return true; }
      for(int i=0;i<NK;i++) if(std::hypot(mx-kn[i].x,my-kn[i].y)<34){
        if(lastKnob==i&&e.time-lastClick<350){ one(kn[i].p,kParams[kn[i].p].def); lastKnob=-1; return true; }
        lastKnob=i; lastClick=e.time; drag=i; lastY=my; editParameter(kn[i].p,true); return true; }
      return false;
    }
    if(drag<0) return false;
    if(drag==dPad){ set(pTouch,0); editParameter(pTouch,false); editParameter(pX,false); editParameter(pY,false); }
    else if(drag==dRise){ set(pRise,0); editParameter(pRise,false); }
    else if(drag==dA||drag==dB){ const int a=drag==dA?pAx:pBx; editParameter(a,false); editParameter(a+1,false); }
    else editParameter(kn[drag].p,false);
    drag=-1; return true;
  }
  bool onMotion(const MotionEvent& e) override {
    if(drag<0) return false; const float mx=e.pos.getX()/sc(), my=e.pos.getY()/sc();
    if(drag==dPad) padTo(pX,pY,mx,my); else if(drag==dA) padTo(pAx,pAy,mx,my); else if(drag==dB) padTo(pBx,pBy,mx,my);
    else if(drag<NK){ const ParamDef& d=kParams[kn[drag].p]; set(kn[drag].p,v[kn[drag].p]+(lastY-my)*(d.max-d.min)/((e.mod&kModifierShift)?900.f:180.f)); lastY=my; }
    return true;
  }
  bool onScroll(const ScrollEvent& e) override {
    const float mx=e.pos.getX()/sc(), my=e.pos.getY()/sc();
    for(int i=0;i<NK;i++) if(std::hypot(mx-kn[i].x,my-kn[i].y)<34){ const ParamDef& d=kParams[kn[i].p]; one(kn[i].p,v[kn[i].p]+e.delta.getY()*(d.max-d.min)*.03f); return true; }
    return false;
  }

  void rr(const R& r,float c){ beginPath(); roundedRect(r.x,r.y,r.w,r.h,c); }
  void label(FontId f,float s,float x,float y,const char* s_,Color c,int al,float ls=0){ fontFaceId(f); fontSize(s); textLetterSpacing(ls); textAlign(al); fillColor(c); text(x,y,s_,nullptr); }
  static Color mix(Color a,Color b,float m){ return Color(a,b,std::clamp(m,0.f,1.f)); }
  void button(const R& r,const char* s,bool on){ rr(r,5); if(on){ fillColor(ink); fill(); } else { strokeColor(ink); strokeWidth(1.4f); stroke(); }
    label(fb,16,r.x+r.w/2,r.y+r.h/2+.5f,s,on?paper:ink,ALIGN_CENTER|ALIGN_MIDDLE,.6f); }

  void onNanoDisplay() override {
    const float s=sc(); beginPath(); rect(0,0,getWidth(),getHeight()); fillColor(paper); fill(); scale(s,s);
    float X,Y; const bool live=point(X,Y), run_=live&&t-tTouch>.3&&v[pHold]<.5f;
    label(fb,PATI_FX?34:38,kRiseB.x,kRiseB.y-16,PATI_FX?"PATI FX":"PATI",ink,ALIGN_LEFT|ALIGN_BASELINE,2.5f);
    { char b[48]; const float f=Engine::freqAt(X); if(f<1000) std::snprintf(b,48,"%.0f Hz  %.0f%%",f,Y*100); else std::snprintf(b,48,"%.1f kHz  %.0f%%",f/1000,Y*100);
      label(fm,17,kRiseB.x+kRiseB.w,kRiseB.y-17,b,mute,ALIGN_RIGHT|ALIGN_BASELINE,.3f); }

    cat.drawBody(*this);
    // ---- pad: lines of wind, bent by the cursor
    rr(kPad,8); fillColor(sea); fill();
    save(); intersectScissor(kPad.x,kPad.y,kPad.w,kPad.h);
    const float cx=X, cy=1-Y, T=(float)t; const int NL=30;
    for(int i=0;i<NL;i++){
      const float ly=(i+.5f)/NL, dy=ly-cy, near=std::exp(-dy*dy*(26-16*Y)); beginPath();
      for(int j=0;j<=180;j++){ const float u=j/180.f, dx=u-cx, foc=std::exp(-dx*dx*7);
        const float swell=.007f*std::sin(u*7+i*.55f+T*.7f)+.004f*std::sin(u*13-i*.9f+T*1.1f);
        const float gust=near*foc*(.012f+.055f*Y)*(.35f+.65f*glow)*std::sin(u*(14+58*X)-T*(3+9*X)*(.3f+glow)+i*.4f);
        const float x_=kPad.x+u*kPad.w, y_=kPad.y+(ly+swell+gust)*kPad.h; j?lineTo(x_,y_):moveTo(x_,y_); }
      Color c=mix(Color(66,107,113),mix(Color(112,190,184),Color(222,240,222),Y*glow),near*(.45f+.55f*glow)); c.alpha=.42f+.58f*near;
      strokeColor(c); strokeWidth(1.1f+1.5f*near*(.4f+.6f*glow)); stroke();
    }
    if(path||run_){ const float ax=px(v[pAx]),ay=py(v[pAy]),bx=px(v[pBx]),by=py(v[pBy]);
      beginPath(); moveTo(ax,ay); lineTo(bx,by); strokeColor(paper); strokeWidth(path?2:1.2f); stroke();
    }
    restore();
    { Color c(paper); c.alpha=.85f; Color bg(sea); bg.alpha=.88f;
      rr({kPad.x+6,kPad.y+7,82,24},4); fillColor(bg); fill(); rr({kPad.x+kPad.w-66,kPad.y+kPad.h-29,60,24},4); fillColor(bg); fill();
      label(fm,15,kPad.x+kPad.w-12,kPad.y+kPad.h-12,"PITCH  +",c,ALIGN_RIGHT|ALIGN_BASELINE,.8f);
      label(fm,15,kPad.x+12,kPad.y+24,"+  INTENSITY",c,ALIGN_LEFT|ALIGN_BASELINE,.8f); }

    cat.drawHead(*this,fb);
    if(!path){ const float hx=px(X),hy=py(Y); beginPath(); circle(hx,hy,13+9*glow); strokeColor(mix(paper,ochre,glow)); strokeWidth(2.4f); stroke(); beginPath(); circle(hx,hy,4); fillColor(mix(paper,ochre,glow)); fill(); }
    cat.drawArms(*this);
    if(!path&&live){ beginPath(); circle(px(X),py(Y),5.5f); fillColor(paper); fill(); strokeColor(ink); strokeWidth(2.4f); stroke(); }
    if(path) for(int k=0;k<2;k++){ const float hx=px(v[k?pBx:pAx]), hy=py(v[k?pBy:pAy]); beginPath(); circle(hx,hy,15); fillColor(k?ochre:paper); fill();
        label(fb,18,hx,hy+.5f,k?"B":"A",ink,ALIGN_CENTER|ALIGN_MIDDLE); }

    // ---- controls
    rr(kRiseB,6); fillColor(run_?ink:red); fill();
    if(run_){ const float d=v[pBx]-v[pAx], e=v[pBy]-v[pAy], pr=std::fabs(d)>std::fabs(e)?(X-v[pAx])/d:(std::fabs(e)>1e-3f?(Y-v[pAy])/e:1);
      save(); intersectScissor(kRiseB.x,kRiseB.y,kRiseB.w*std::clamp(pr,0.f,1.f),kRiseB.h); rr(kRiseB,6); fillColor(red); fill(); restore(); }
    label(fb,30,kRiseB.x+kRiseB.w/2,kRiseB.y+kRiseB.h/2+1,run_?"STOP":"RISE",Color(255,250,240),ALIGN_CENTER|ALIGN_MIDDLE,2);
    button(kHoldB,"HOLD",v[pHold]>.5f); button(kPathB,path?"DONE":"SET A / B",path);
    label(fm,15,kLen.x,kLen.y-7,"LENGTH, BARS",mute,ALIGN_LEFT|ALIGN_BASELINE,.6f);
    const int L=(int)(v[pLength]+.5f); const float cw=kLen.w/7;
    rr(kLen,5); fillColor(line); fill();
    for(int i=0;i<7;i++){ if(i==L){ rr({kLen.x+i*cw+2,kLen.y+2,cw-4,kLen.h-4},4); fillColor(ink); fill(); }
      label(fb,17,kLen.x+(i+.5f)*cw,kLen.y+kLen.h/2+.5f,kBarNames[i],i==L?paper:ink,ALIGN_CENTER|ALIGN_MIDDLE); }
    for(int i=0;i<NK;i++) knob(kn[i]);
    label(fm,14,kLen.x+kLen.w,H-8,"made by Doğucan Ali Aslantürk",mute,ALIGN_RIGHT|ALIGN_BASELINE,.4f);
    // curve preview: what RISE will do over time
    const R c{556,596,220,62}; rr(c,5); fillColor(line); fill(); const float ex=std::pow(2.f,v[pCurve]*2);
    beginPath(); for(int j=0;j<=60;j++){ const float u=j/60.f, q=v[pAx]+(v[pBx]-v[pAx])*std::pow(u,ex), x_=c.x+10+u*(c.w-20), y_=c.y+c.h-9-q*(c.h-18); j?lineTo(x_,y_):moveTo(x_,y_); }
    strokeColor(red); strokeWidth(2.6f); lineCap(ROUND); lineJoin(ROUND); stroke();
  }
  void knob(const Knob& k){ const ParamDef& d=kParams[k.p]; const float n=(v[k.p]-d.min)/(d.max-d.min), a0=2.356f, a1=7.069f, a=a0+(a1-a0)*n, r=25;
    const float z=k.p==pCurve?a0+(a1-a0)*.5f:k.p==pOutput?a0+(a1-a0)*(24/36.f):a0;
    lineCap(BUTT); beginPath(); arc(k.x,k.y,r,a0,a1,CW); strokeColor(line); strokeWidth(6); stroke();
    if(std::fabs(a-z)>.01f){ beginPath(); arc(k.x,k.y,r,std::min(a,z),std::max(a,z),CW); strokeColor(ink); strokeWidth(6); stroke(); }
    beginPath(); moveTo(k.x+std::cos(a)*8,k.y+std::sin(a)*8); lineTo(k.x+std::cos(a)*20,k.y+std::sin(a)*20); strokeColor(ink); strokeWidth(3); stroke();
    char b[16]; const bool act=drag>=0&&drag<NK&&kn[drag].p==k.p;
    if(k.p==pOutput) std::snprintf(b,16,"%+.1f dB",v[k.p]); else if(k.p==pCurve) std::snprintf(b,16,"%+.0f",v[k.p]*100); else std::snprintf(b,16,"%.0f%%",v[k.p]*100);
    label(fm,15,k.x,k.y+44,act?b:k.n,act?red:ink,ALIGN_CENTER|ALIGN_BASELINE,.6f); }
  DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PatiUI)
};
UI* createUI(){ return new PatiUI(); }
END_NAMESPACE_DISTRHO
