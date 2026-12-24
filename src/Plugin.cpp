// License: MIT with Commons Clause (free to use and modify, not to sell), see LICENSE
// Pati, Copyright (C) 2026 Doğucan Ali Aslantürk (W3RDD)
#include "DistrhoPlugin.hpp"
#include "Engine.hpp"
START_NAMESPACE_DISTRHO
class PatiPlugin : public Plugin {
  Engine e;
public:
  PatiPlugin():Plugin(kParamCount,0,0){ e.init(getSampleRate()); }
protected:
  const char* getLabel() const override { return PATI_FX?"PatiFX":"Pati"; }
  const char* getMaker() const override { return DISTRHO_PLUGIN_BRAND; }
  const char* getDescription() const override { return "Riser on an XY pad."; }
  const char* getLicense() const override { return "MIT with Commons Clause"; }
  uint32_t getVersion() const override { return d_version(1,1,2); }
  void initParameter(uint32_t i,Parameter& q) override {
    const ParamDef& d=kParams[i]; q.name=d.name; q.symbol=d.symbol; q.ranges=ParameterRanges(d.def,d.min,d.max);
    q.hints=d.kind==3?kParameterIsOutput:kParameterIsAutomatable;
    if(d.kind==1) q.hints|=kParameterIsBoolean;
    if(i==pOutput) q.unit="dB";
    if(i==pLength){ q.hints|=kParameterIsInteger; q.unit="bars"; q.enumValues.count=7; q.enumValues.restrictedMode=true;
      ParameterEnumerationValue* v=new ParameterEnumerationValue[7]; for(int j=0;j<7;j++){ v[j].value=j; v[j].label=kBarNames[j]; } q.enumValues.values=v; }
#if !PATI_FX
    if(i==pLayer) q.hints|=kParameterIsHidden;
#endif
  }
  float getParameterValue(uint32_t i) const override { return i==oX?e.posX:i==oY?e.posY:i==oLevel?e.level:e.p[i]; }
  void setParameterValue(uint32_t i,float v) override { if(i<oX) e.p[i]=v; }
  void activate() override { e.reset(); }
  void sampleRateChanged(double r) override { e.init(r); }
  void run(const float** in,float** out,uint32_t n,const MidiEvent* ev,uint32_t nev) override {
    const TimePosition& t=getTimePosition(); double bpm=120,bar=4;
    if(t.bbt.valid&&t.bbt.beatsPerMinute>1){ bpm=t.bbt.beatsPerMinute; if(t.bbt.beatsPerBar>0&&t.bbt.beatType>0) bar=t.bbt.beatsPerBar*4.0/t.bbt.beatType; }
    uint32_t pos=0;
    auto go=[&](uint32_t to){ if(to<=pos)return; float*o[2]={out[0]+pos,out[1]+pos}; const float*a[2]={nullptr,nullptr};
#if PATI_FX
      a[0]=in[0]+pos; a[1]=in[1]+pos;
#endif
      e.process(a,o,(int)(to-pos),bpm,bar,PATI_FX); pos=to; };
    for(uint32_t i=0;i<nev;i++){ const MidiEvent& m=ev[i]; if(m.size<3||m.size>4)continue; go(std::min(m.frame,n));
      const uint8_t s=m.data[0]&0xF0; if(s==0x90&&m.data[2]) e.noteOn(m.data[1]); else if(s==0x80||s==0x90) e.noteOff(m.data[1]);
      else if(s==0xB0&&(m.data[1]==120||m.data[1]==123)) e.allOff(); }
    go(n); (void)in;
  }
  DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PatiPlugin)
};
Plugin* createPlugin(){ return new PatiPlugin(); }
END_NAMESPACE_DISTRHO
