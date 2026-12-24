// License: MIT with Commons Clause (free to use and modify, not to sell), see LICENSE
// Pati, Copyright (C) 2026 Doğucan Ali Aslantürk (W3RDD)
#pragma once
// The cat that sleeps on the pad. Arms are verlet ropes, so they dangle, stretch and fall for real.
#include "NanoVG.hpp"
#include <algorithm>
#include <cmath>
USE_NAMESPACE_DGL

struct Cat {
  static const int N=12; static constexpr float IDLE=158;
  struct P{ float x,y,ox,oy; };
  struct Arm { P n[N]; float len=IDLE, fromX=0,fromY=0; } arm[2];
  float cx,edge,grab=0,awake=0,inten=0,lookX=0,lookY=.6f,T=0,acc=0,purr=0; bool held=false;
  const Color ink{21,42,49}, fur{240,151,72}, dark{205,100,45}, cream{254,241,217}, pink{232,128,122}, iris{205,222,120};

  Cat(float c,float e):cx(c),edge(e){ for(int a=0;a<2;a++) for(int i=0;i<N;i++){ P&p=arm[a].n[i]; p.x=p.ox=sx(a); p.y=p.oy=sy()+IDLE*i/(N-1); } for(int i=0;i<200;i++) step(1/120.f,false,0,0); }
  float sx(int a) const { return cx+(a?122.f:-122.f); } float sy() const { return edge-12; }

  // hold: is something to be held; (px,py): where, in window units; y: intensity
  void update(float dt,bool hold,float px,float py,float y){
    dt=std::min(dt,.1f); acc+=dt;
    if(hold&&!held) for(auto&a:arm){ a.fromX=a.n[N-1].x; a.fromY=a.n[N-1].y; }
    if(!hold) grab=0; held=hold;
    while(acc>=1/120.f){ acc-=1/120.f; step(1/120.f,hold,px,py); }
    const float k=1-std::exp(-dt*9), kq=1-std::exp(-dt*(hold?16:2.2f));
    awake+=kq*((hold?1.f:0.f)-awake); inten+=k*((hold?y:0)-inten);
    lookX+=k*((hold?std::clamp((px-cx)/230,-1.f,1.f):0)-lookX); lookY+=k*((hold?std::clamp((py-edge+30)/330,-.3f,1.f):.6f)-lookY);
  }
  void step(float dt,bool hold,float px,float py){
    T+=dt; if(hold) grab=std::min(1.f,grab+dt/.16f);
    const float e=1-(1-grab)*(1-grab)*(1-grab);
    for(int a=0;a<2;a++){ Arm&A=arm[a]; P*n=A.n; const float side=a?1.f:-1.f;
      for(int i=1;i<N;i++){ const float vx=(n[i].x-n[i].ox)*.985f, vy=(n[i].y-n[i].oy)*.985f; n[i].ox=n[i].x; n[i].oy=n[i].y;
        n[i].x+=vx+std::sin(T*1.25f+a*1.9f+i*.12f)*26*dt*dt*(i/(float)N)*4; n[i].y+=vy+1500*dt*dt; }
      float want=IDLE;
      if(hold){ const float tx=px+side*23, ty=py-3, gx=A.fromX+(tx-A.fromX)*e, gy=A.fromY+(ty-A.fromY)*e;
        const float f=grab<1?1.f:1-std::exp(-dt/.03f); // once caught, the paws chase the point
        n[N-1].x+=0; P&w=n[N-1]; w.x=w.ox+(gx-w.ox)*f; w.y=w.oy+(gy-w.oy)*f;
        want=std::max(IDLE*.8f,std::hypot(w.x-sx(a),w.y-sy())*1.05f); }
      A.len+=(want-A.len)*(1-std::exp(-dt*(hold?40:7)));
      const float seg=A.len/(N-1);
      for(int it=0;it<14;it++){ n[0].x=sx(a); n[0].y=sy();
        for(int i=0;i<N-1;i++){ float dx=n[i+1].x-n[i].x, dy=n[i+1].y-n[i].y, d=std::hypot(dx,dy)+1e-4f, c=(d-seg)/d;
          float wa=i?.5f:0, wb=(hold&&i==N-2)?0:.5f; if(wa+wb<=0) continue; const float s=wa+wb; wa/=s; wb/=s;
          n[i].x+=dx*c*wa; n[i].y+=dy*c*wa; n[i+1].x-=dx*c*wb; n[i+1].y-=dy*c*wb; } } }
  }

  static void fs(NanoVG&g,Color f,Color s,float w){ g.fillColor(f); g.fill(); g.strokeColor(s); g.strokeWidth(w); g.stroke(); }
  static void ln(NanoVG&g,float x1,float y1,float qx,float qy,float x2,float y2,Color c,float w){ g.beginPath(); g.moveTo(x1,y1); g.quadTo(qx,qy,x2,y2); g.strokeColor(c); g.strokeWidth(w); g.stroke(); }

  void drawBody(NanoVG& g){
    g.lineCap(NanoVG::ROUND); g.lineJoin(NanoVG::ROUND);
    const float b=std::sin(T*(1.5f+awake*1.5f))*2.6f, E=edge+3;
    // tail
    const float s=std::sin(T*(1.1f+3.5f*awake*inten)), tx=cx+160, w2=s*(9+12*awake);
    for(int k=0;k<2;k++){ g.beginPath(); g.moveTo(tx-14,E-20); g.bezierTo(tx+52,E-18,tx+44+w2*.5f,E-88,tx+30+w2,E-112); g.bezierTo(tx+22+w2,E-132,tx+44+w2*1.4f,E-150,tx+58+w2*1.6f,E-136);
      g.strokeColor(k?fur:ink); g.strokeWidth(k?21:28); g.stroke(); }
    { const float qx=tx+58+w2*1.6f,qy=E-136; g.beginPath(); g.circle(qx,qy,10.4f); g.fillColor(dark); g.fill();
      ln(g,tx+26+w2*.6f,E-78,tx+36+w2*.6f,E-75,tx+45+w2*.6f,E-76,dark,6); ln(g,tx+20+w2,E-108,tx+30+w2,E-104,tx+40+w2,E-107,dark,6); }
    // loaf
    g.beginPath(); g.moveTo(cx-146,E); g.bezierTo(cx-152,E-52,cx-96,E-74-b,cx-30,E-86-b); g.bezierTo(cx+30,E-120-b*1.6f,cx+118,E-126-b*1.6f,cx+158,E-74-b); g.bezierTo(cx+182,E-42,cx+178,E-8,cx+166,E); g.closePath(); fs(g,fur,ink,3.6f);
    ln(g,cx+82,E-107-b*1.5f,cx+90,E-92,cx+88,E-76,dark,8); ln(g,cx+112,E-101-b*1.5f,cx+121,E-86,cx+117,E-68,dark,8); ln(g,cx+140,E-84-b,cx+147,E-70,cx+142,E-54,dark,8);
    // back paw peeking over the edge
    g.beginPath(); g.ellipse(cx+150,E-6,25,13); fs(g,cream,ink,3.4f);
    ln(g,cx+143,E-3,cx+142,E,cx+143,E+3,ink,2.4f); ln(g,cx+155,E-3,cx+156,E,cx+155,E+3,ink,2.4f);
  }

  void drawHead(NanoVG& g,NanoVG::FontId font){
    const float br=std::sin(T*(1.5f+awake*1.5f)-.5f)*1.8f, lift=awake*(9+7*inten);
    const float hx=cx+lookX*9*awake, hy=edge-34-lift+br*(1-awake*.5f), sq=1-awake; // sq: squashed flat while asleep
    const float w=97+sq*5, up=57-sq*5, dn=46+sq*2, tw=std::pow(std::max(0.f,std::sin(T*.9f)),40.f)*7, back=inten*awake*13;
    g.save(); g.translate(hx,hy); g.rotate((1-awake)*.045f+lookX*.06f*awake);
    // ears
    for(int s=-1;s<=1;s+=2){ const float q=s>0?tw:0;
      g.beginPath(); g.moveTo(s*28,-up+7); g.quadTo(s*(50+back+q),-up-40+back*1.3f,s*(66+back+q),-up-33+back*1.4f); g.quadTo(s*(83+back*.4f),-up-8,s*84,-up+36); g.closePath(); fs(g,fur,ink,3.6f);
      g.beginPath(); g.moveTo(s*44,-up+8); g.quadTo(s*(56+back+q),-up-20+back*1.3f,s*(64+back+q),-up-19+back*1.4f); g.quadTo(s*74,-up+2,s*74,-up+22); g.closePath(); g.fillColor(pink); g.fill(); }
    // head
    g.beginPath(); g.moveTo(0,-up); g.bezierTo(w*.62f,-up-2,w,-up*.45f,w,4); g.bezierTo(w,dn*.8f,w*.6f,dn,0,dn); g.bezierTo(-w*.6f,dn,-w,dn*.8f,-w,4); g.bezierTo(-w,-up*.45f,-w*.62f,-up-2,0,-up); g.closePath(); fs(g,fur,ink,3.8f);
    ln(g,0,-up+6,0,-up+14,0,-up+22,dark,8); ln(g,-19,-up+8,-18,-up+13,-16,-up+18,dark,7); ln(g,19,-up+8,18,-up+13,16,-up+18,dark,7);
    for(int s=-1;s<=1;s+=2){ ln(g,s*(w-7),-3,s*(w-15),-1,s*(w-23),-2,dark,6.5f); ln(g,s*(w-10),11,s*(w-17),11,s*(w-24),9,dark,6.5f); }
    const float fx=lookX*10*awake, fy=(lookY-.4f)*7*awake;
    // muzzle
    g.beginPath(); g.ellipse(fx-14,20+fy,19,15); g.ellipse(fx+14,20+fy,19,15); g.fillColor(cream); g.fill();
    const float op=std::clamp((inten-.55f)*2.4f,0.f,1.f)*awake;
    if(op>.03f){ g.beginPath(); g.ellipse(fx,25+fy+op*4,6+op*4,2+op*9); fs(g,Color(126,44,46),ink,2.6f); g.beginPath(); g.ellipse(fx,29+fy+op*7,4+op*2,op*4.5f); g.fillColor(pink); g.fill(); }
    ln(g,fx,16+fy,fx-1,25+fy,fx-11,22+fy,ink,2.8f); ln(g,fx,16+fy,fx+1,25+fy,fx+11,22+fy,ink,2.8f);
    g.beginPath(); g.moveTo(fx-7,9+fy); g.quadTo(fx,6+fy,fx+7,9+fy); g.quadTo(fx+3,16+fy,fx,16.5f+fy); g.quadTo(fx-3,16+fy,fx-7,9+fy); g.closePath(); fs(g,pink,ink,2.2f);
    for(int s=-1;s<=1;s+=2) for(int i=0;i<2;i++) ln(g,fx+s*32,18+fy+i*7,s*62+fx,12+fy+i*10,s*(88+fx*s*.4f),14+fy+i*13+br,cream,1.8f);
    // eyes
    const float blink=std::fmod(T,4.3f)<.13f?.08f:1.f, open=std::clamp(awake*1.3f-.2f,0.f,1.f)*(.62f+.38f*inten)*blink;
    for(int s=-1;s<=1;s+=2){ const float ex=s*40+fx*.8f, ey=-8+fy*.8f;
      if(open<.12f) ln(g,ex-14,ey,ex,ey+11,ex+14,ey,ink,3.8f);
      else { const float R=16.5f, h=R*open; g.save(); g.beginPath(); g.ellipse(ex,ey,R,h); fs(g,iris,ink,3.4f);
        const float pw=5+7*inten, ph=std::min(h-2.5f,12.5f), ox=lookX*(R-pw-2), oy=(lookY-.2f)*std::max(0.f,h-ph*.7f)*.55f;
        g.beginPath(); g.ellipse(ex+ox,ey+oy,pw,ph); g.fillColor(ink); g.fill(); g.beginPath(); g.circle(ex+ox-pw*.35f,ey+oy-ph*.42f,2.8f); g.fillColor(Color(255,255,255)); g.fill();
        if(open<.85f){ g.beginPath(); g.moveTo(ex-R-1,ey-h*.42f); g.quadTo(ex,ey-h*1.2f,ex+R+1,ey-h*.42f); g.strokeColor(ink); g.strokeWidth(4.4f); g.stroke(); }
        g.restore(); } }
    g.restore();
    // sleeping
    if(awake<.5f) for(int i=0;i<3;i++){ const float u=std::fmod(T*.28f+i/3.f,1.f); Color c(ink); c.alpha=(1-2*awake)*std::sin(u*3.14159f)*.8f;
      g.fontFaceId(font); g.fontSize(15+u*13); g.textAlign(NanoVG::ALIGN_CENTER|NanoVG::ALIGN_MIDDLE); g.fillColor(c); g.text(cx-98-u*34+std::sin(u*8)*5,edge-88-u*68,"z",nullptr); }
  }

  void path(NanoVG& g,const Arm& A){ const P*n=A.n; g.beginPath(); g.moveTo(n[0].x,n[0].y); for(int i=1;i<N-1;i++) g.quadTo(n[i].x,n[i].y,(n[i].x+n[i+1].x)/2,(n[i].y+n[i+1].y)/2); g.lineTo(n[N-1].x,n[N-1].y); }
  void drawArms(NanoVG& g){
    g.lineCap(NanoVG::ROUND); g.lineJoin(NanoVG::ROUND);
    for(int a=0;a<2;a++){ Arm&A=arm[a]; const P*n=A.n; const float w=34*std::clamp(std::sqrt(IDLE/A.len),.6f,1.f);
      path(g,A); g.strokeColor(ink); g.strokeWidth(w+7); g.stroke(); path(g,A); g.strokeColor(fur); g.strokeWidth(w); g.stroke();
      g.beginPath(); g.circle(n[0].x,n[0].y-5,20); g.fillColor(fur); g.fill(); // melt the shoulder into the body
      for(int i=3;i<8;i+=2){ const float dx=n[i+1].x-n[i-1].x, dy=n[i+1].y-n[i-1].y, d=std::hypot(dx,dy)+1e-3f, ux=dx/d, uy=dy/d, o=a?1.f:-1.f, x=(n[i-1].x+2*n[i].x+n[i+1].x)/4, y=(n[i-1].y+2*n[i].y+n[i+1].y)/4;
        const float nx=-uy*-o, ny=ux*-o, r=w*.5f-3; ln(g,x+nx*r,y+ny*r,x+ux*3+nx*r*.4f,y+uy*3+ny*r*.4f,x-nx*r*.15f,y-ny*r*.15f,dark,w*.2f); }
      // paw: hangs along the arm, turns inwards to clasp the point
      const float ang=std::atan2(n[N-1].y-n[N-3].y,n[N-1].x-n[N-3].x)-1.5708f, side=a?1.f:-1.f;
      float to=side*.95f-ang; to=std::remainder(to,6.28318f); const float rot=ang+to*grab*(held?1:0);
      g.save(); g.translate(n[N-1].x,n[N-1].y); g.rotate(rot);
      g.beginPath(); g.moveTo(-17,-9); g.bezierTo(-24,8,-20,20,-9,20); g.quadTo(0,24,9,20); g.bezierTo(20,20,24,8,17,-9); g.quadTo(0,-17,-17,-9); g.closePath(); fs(g,cream,ink,3.4f);
      ln(g,-6.5f,10,-7.5f,14,-6.5f,18.5f,ink,2.6f); ln(g,6.5f,10,7.5f,14,6.5f,18.5f,ink,2.6f);
      g.restore(); }
  }
};
