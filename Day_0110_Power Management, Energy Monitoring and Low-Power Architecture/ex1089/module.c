#include "module.h"

bool rms(const int16_t *a,size_t n,uint16_t *out){if(!a||!out||!n||n>16)return false;uint64_t sum=0;for(size_t i=0;i<n;++i){int64_t x=a[i];sum+=(uint64_t)(x*x);}uint64_t mean=sum/n;uint32_t l=0,r=32769;while(r-l>1){uint32_t m=l+(r-l)/2;if((uint64_t)m*m<=mean)l=m;else r=m;}*out=(uint16_t)l;return true;}
