#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

enum{CAP=16};typedef struct{double gain,offset,rms;} Model;
static bool fit(const double *x,const double *y,size_t n,double limit,Model *out){if(!x||!y||!out||n<2||n>CAP||!isfinite(limit)||limit<0)return false;double mx=0,my=0;for(size_t i=0;i<n;i++){if(!isfinite(x[i])||!isfinite(y[i])||x[i]<0||x[i]>4095||y[i]<0||y[i]>5000)return false;mx+=x[i];my+=y[i];}mx/=(double)n;my/=(double)n;double xx=0,xy=0;for(size_t i=0;i<n;i++){double dx=x[i]-mx;xx+=dx*dx;xy+=dx*(y[i]-my);}if(xx<1e-9)return false;Model m={xy/xx,0,0};m.offset=my-m.gain*mx;if(!isfinite(m.gain)||m.gain<=0)return false;for(size_t i=0;i<n;i++){double e=y[i]-(m.gain*x[i]+m.offset);m.rms+=e*e;}m.rms=sqrt(m.rms/(double)n);if(!isfinite(m.rms)||m.rms>limit)return false;*out=m;return true;}
static bool predict(const Model *m,unsigned raw,double *out){if(!m||!out||raw>4095)return false;double v=m->gain*raw+m->offset;if(!isfinite(v)||v<0||v>5000)return false;*out=v;return true;}
int main(void){double x[]={0,1000,2000,3000},y[4];Model m={0};unsigned n=0;for(unsigned g=1;g<=12;g++)for(unsigned o=0;o<=20;o++){double gain=(double)g/10;for(size_t i=0;i<4;i++)y[i]=gain*x[i]+o;assert(fit(x,y,4,1e-8,&m));assert(fabs(m.gain-gain)<1e-12&&fabs(m.offset-o)<1e-9);n++;}double ref[]={10,810,1610,2410};assert(fit(x,ref,4,.01,&m));Model saved=m;double bad[]={10,810,1610,4000},same[]={1,1,1,1};assert(!fit(x,bad,4,.01,&m)&&m.gain==saved.gain&&m.offset==saved.offset&&m.rms==saved.rms);assert(!fit(same,ref,4,.01,&m));double v;assert(predict(&m,1500,&v)&&fabs(v-1210)<1e-8);printf("Gain=%.6f offset=%.3f mV; ADC 1500 -> %.3f mV\n",m.gain,m.offset,v);printf("%u exact calibration models; residual and degeneracy rollback: PASS\n",n);}
