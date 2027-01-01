#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
const uint16_t x[]={1000,2750,3500}; unsigned checks=0;for(unsigned h=0;h<729;h++){Service s={0}; assert(service_init(&s,(Config){2500,3000})==S_OK); Reading r={99,true};assert(service_read(&s,&r)==S_EMPTY&&r.raw==99);bool active=false;unsigned v=h;for(unsigned i=0;i<6;i++){unsigned k=v%3;v/=3;if(k==0)active=false;else if(k==2)active=true;assert(service_feed(&s,x[k])==S_OK);assert(service_read(&s,&r)==S_OK&&r.raw==x[k]&&r.active==active);assert(service_feed(&s,4096)==S_INVALID&&s.latest.raw==x[k]);++checks;}assert(service_stop(&s)==S_OK&&service_feed(&s,0)==S_STATE);}
printf("729 histories; %u measurement checks: PASS\n",checks);
return 0;
}
