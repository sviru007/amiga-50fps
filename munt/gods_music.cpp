// gods_music.cpp : plays a list of MIDI events with the Munt synth engine (mt32emu) and packs the result for the Gods 50 fps patch.
// Copyright (C) 2026 SviRu. Licensed under the GNU LGPL, version 2.1 or (at your option) any later version, like mt32emu itself.
// No Roland ROM is used: the tables (64 KB) and the samples (256 K x 16 bit, log) are our own and come from the web page.
// graj(sounds, events, length, output, max frames) -> frames ; kod() packs 32 kHz stereo into 4-bit blocks for Paula
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstddef>
#include <string>
#include <vector>
#define private public
#define MT32EMU_API_TYPE 0
#include <mt32emu/mt32emu.h>
#undef private
using namespace MT32Emu;
static const File::SHA1Digest NIC="";
static const ROMInfo IC={65536,NIC,ROMInfo::Control,"ctrl_mt32_1_07","wlasne tabele",ROMInfo::Full,NULL},IP={524288,NIC,ROMInfo::PCM,"pcm_mt32","wlasne probki",ROMInfo::Full,NULL};
struct Obraz{ File*f; bool o; const ROMInfo*i; };	// same layout as ROMImage, without the checksum test
extern "C" uint32_t graj(const uint8_t*W,const uint8_t*E,uint32_t le,float*X,uint32_t maks){
  static uint8_t zero[524288]; ArrayFile a(W,65536),b(zero,524288); Obraz oa={&a,false,&IC},ob={&b,false,&IP}; Synth s;
  if(!s.open(*reinterpret_cast<ROMImage*>(&oa),*reinterpret_cast<ROMImage*>(&ob),64,AnalogOutputMode_DIGITAL_ONLY)) return 0;
  memcpy(s.pcmROMData,W+65536,524288); s.setMIDIDelayMode(MIDIDelayMode_IMMEDIATE); s.setMIDIEventQueueSize(4096); uint32_t t=0,p=0,h[2];
  while(p+8<=le){ memcpy(h,E+p,8); p+=8; if(h[0]>maks) h[0]=maks;
    while(t<h[0]){ uint32_t n=h[0]-t; if(n>4096) n=4096; s.render(X+2*t,n); t+=n; }
    if(!h[1]||p+h[1]>le) break; const uint8_t*d=E+p; p+=h[1];
    if(d[0]==0xf0) s.playSysexNow(d,h[1]); else { uint32_t m=0; for(uint32_t i=0;i<h[1];i++) m|=(uint32_t)d[i]<<(8*i); s.playMsg(m); } }	// through the queue: playMsgNow loses notes while the engine is still muting the previous one
  return t; }
#include <cstdlib>
extern "C" void*bufor(uint32_t n){ return malloc(n); }
extern "C" void zwolnij(void*p){ free(p); }
// ---- GMUS encoder: 32 kHz stereo -> Paula period, blocks of 32 samples per channel, 4 bits each
#include <cmath>
#include <algorithm>
typedef std::vector<double> V;
static double bes(double x){ double s=1,t=1; for(int k=1;k<60;k++){ t*=x*x/(4.*k*k); s+=t; if(t<1e-14*s) break; } return s; }
static void ulamek(double x,int m,int&a,int&b){ double e=9; a=b=1; for(int q=1;q<=m;q++){ int p=(int)std::floor(x*q+.5); double d=std::fabs(x-(double)p/q); if(d<e-1e-13){ e=d; a=p; b=q; } } }
static double perc(V v,double p){ double i=p/100*(v.size()-1); size_t k=(size_t)i; std::nth_element(v.begin(),v.begin()+k,v.end()); double a=v[k],b=k+1<v.size()?*std::min_element(v.begin()+k+1,v.end()):a; return a+(b-a)*(i-k); }
static uint32_t koduj(const float*X,uint32_t N,double sek,int okres,uint8_t*O){
  const double cel=3546895./okres; int U,D; ulamek(cel/32000,500,U,D); const int mx=std::max(U,D),H=10*mx; V h(2*H+1); double s=0,pi=3.14159265358979323846;
  for(int i=0;i<=2*H;i++){ double t=(i-H)/(double)mx,q=(i-H)/(double)H; h[i]=(i==H?1:std::sin(pi*t)/(pi*t))*bes(7*std::sqrt(std::max(0.,1-q*q))); s+=h[i]; } for(double&v:h) v*=U/s;
  uint32_t M=(uint32_t)(((uint64_t)N*U+D-1)/D),n=(uint32_t)(sek*cel)/32*32; if(n>M) n=M/32*32; const uint32_t tn=std::min(M-n,(uint32_t)((M/cel-n/cel<4?2.5:.02)*cel)); V a[2];
  for(int c=0;c<2;c++){ V y(n+tn); for(uint32_t m=0;m<n+tn;m++){ int64_t t=(int64_t)m*D; int64_t k0=(t-H+U-1)/U,k1=(t+H)/U; if(k0<0) k0=0; if(k1>=N) k1=(int64_t)N-1; double v=0; for(int64_t k=k0;k<=k1;k++) v+=X[2*k+c]*h[t-k*U+H]; y[m]=v; }
    a[c].assign(y.begin(),y.begin()+n); for(uint32_t i=0;i<tn;i++) a[c][i]+=y[n+i]*std::sqrt(tn>1?1-(double)i/(tn-1):1);
    double w=std::tan(pi*2500/cel),b0=1/(1+w),a1=(w-1)/(w+1); V g=a[c]; for(int r=0;r<2;r++){ double px=0,py=0; for(int o=0;o<2;o++) for(uint32_t i=0;i<n;i++){ if(!o&&i<n-std::min(n,2000u)) continue; double x=g[i],q=b0*(x-px)-a1*py; px=x; py=q; if(o) g[i]=q; } std::reverse(g.begin(),g.end()); }
    for(uint32_t i=0;i<n;i++) a[c][i]+=.45*g[i]; }
  int k=(int)(.004*cel); V m(n),z(n),y(n); for(uint32_t i=0;i<n;i++) z[i]=std::max(std::fabs(a[0][i]),std::fabs(a[1][i]));
  for(uint32_t i=0;i<n;i++){ double v=0; for(int j=-k;j<=k;j++){ int64_t q=(int64_t)i+j; if(q>=0&&q<n&&z[q]>v) v=z[q]; } m[i]=v; }
  double pr=perc(m,70),al=1-std::exp(-1/(.12*cel)),e=1; for(double&v:m) v=v>pr?1/std::sqrt(std::max(v,1e-9)/pr):1; for(int q=0;q<2;q++) for(uint32_t i=0;i<n;i++){ e=std::min(m[i],e+al*(1-e)); y[i]=e; }
  double u=0; for(int j=-k/2;j<k-k/2;j++) u+=y[(j+n)%n]; V all; all.reserve(2*(size_t)n); for(uint32_t i=0;i<n;i++){ for(int c=0;c<2;c++){ a[c][i]*=u/k; all.push_back(std::fabs(a[c][i])); } u+=y[(i+k-k/2)%n]-y[(i+n-k/2)%n]; }
  double sk=122/std::max(perc(all,99.9),1e-9); for(int c=0;c<2;c++) for(double&v:a[c]){ v*=sk; double q=std::fabs(v); if(q>105) v=(v<0?-1:1)*(105+22*std::tanh((q-105)/22)); }
  static const double SK[16]={.6,.9,1.3,1.8,2.4,3.1,4,5.2,6.7,8.6,11,14,18,23,29,36},P[16]={-9.2,-6.6,-4.7,-3.3,-2.2,-1.3,-.6,0,.6,1.3,2.2,3.3,4.7,6.6,9.2,12.5}; int T[16][16];
  for(int i=0;i<16;i++) for(int j=0;j<16;j++) T[i][j]=(int)std::max(-127.,std::min(127.,std::nearbyint(P[j]*SK[i]/1.25)));
  const uint32_t B=n/32; memset(O,0,16); memcpy(O,"GMUS",4); O[4]=okres>>8; O[5]=okres&255; O[7]=36; for(int i=0;i<4;i++) O[8+i]=B>>(24-8*i)&255; uint8_t*o=O+16;
  for(uint32_t b=0;b<B;b++) for(int c=0;c<2;c++,o+=18){ const double*x=&a[c][32*(size_t)b]; int st=(int)std::max(-127.,std::min(127.,std::nearbyint(x[0]))); double best=1e18;
    for(int t=0;t<16;t++){ int w=st; double er=0; uint8_t q[32]; for(int i=0;i<32&&er<best;i++){ int bj=0; double be=1e9; for(int j=0;j<16;j++){ int v=w+T[t][j]; if(v>127||v<-127) continue; double d=std::fabs(v-x[i]); if(d<be){ be=d; bj=j; } } w+=T[t][bj]; q[i]=bj; er+=(w-x[i])*(w-x[i]); }
      if(er<best){ best=er; o[0]=t; o[1]=(uint8_t)st; for(int i=0;i<16;i++) o[2+i]=q[2*i]<<4|q[2*i+1]; } } }
  return 16+36*B; }
extern "C" uint32_t kod(const float*X,uint32_t N,double sek,int okres,uint8_t*O){ return koduj(X,N,sek,okres,O); }
#ifndef __EMSCRIPTEN__
#ifndef BIBL
static std::vector<uint8_t> wcz(const char*n){ std::vector<uint8_t> v; FILE*f=fopen(n,"rb"); if(!f) return v; fseek(f,0,SEEK_END); v.resize(ftell(f)); rewind(f); fread(v.data(),1,v.size(),f); fclose(f); return v; }
int main(int c,char**v){ if(c<4) return 1; auto W=wcz(v[1]),E=wcz(v[2]); if(W.size()!=65536+524288) return 2; uint32_t m=0,h[2]; for(size_t p=0;p+8<=E.size();p+=8+h[1]){ memcpy(h,&E[p],8); m=h[0]; if(!h[1]) break; }
  std::vector<float> X(2*(size_t)m+2); uint32_t t=graj(W.data(),E.data(),(uint32_t)E.size(),X.data(),m); if(!t) return 4; FILE*o=fopen(v[3],"wb"); fwrite(X.data(),8,t,o); fclose(o); printf("%u\n",t); return 0; }
#endif
#endif
