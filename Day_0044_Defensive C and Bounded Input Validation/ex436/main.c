#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

typedef struct{uint16_t interval;bool enabled;} Config;
static bool decode(const uint8_t *p,size_t n,Config *out){if(!p||!out||n!=7)return false;Config c={0};unsigned seen=0;size_t pos=0;while(pos<n){if(n-pos<2)return false;unsigned type=p[pos++];size_t len=p[pos++];if(len>n-pos)return false;if(type==1&&len==2&&!(seen&1U)){uint32_t v=((uint32_t)p[pos]<<8)|p[pos+1];if(v<10||v>1000)return false;c.interval=(uint16_t)v;seen|=1U;}else if(type==2&&len==1&&!(seen&2U)){if(p[pos]>1)return false;c.enabled=p[pos]!=0;seen|=2U;}else return false;pos+=len;}if(seen!=3)return false;*out=c;return true;}
int main(void){uint8_t good[]={1,2,0,200,2,1,1};Config c={100,false};CHECK(decode(good,7,&c)&&c.interval==200&&c.enabled);for(size_t i=0;i<7;++i)CHECK(!decode(good,i,&c));uint8_t bad[7];for(size_t i=0;i<7;++i){memcpy(bad,good,7);bad[i]=(i==3)?0:255;CHECK(!decode(bad,7,&c));CHECK(c.interval==200&&c.enabled);}uint8_t duplicate[]={2,1,0,2,1,1,0};CHECK(!decode(duplicate,7,&c));uint8_t reverse[]={2,1,0,1,2,3,232};CHECK(decode(reverse,7,&c)&&c.interval==1000&&!c.enabled);puts("Interval=200 enabled=1; invalid inputs preserved configuration; reverse order PASS");}
