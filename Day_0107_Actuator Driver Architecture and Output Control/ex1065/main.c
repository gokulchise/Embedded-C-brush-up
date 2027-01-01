#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned h=0;h<3125;++h){Act a={0};bool faulted=false,locked=false,run=false;unsigned code=h;for(unsigned i=0;i<5;++i){unsigned e=code%5;code/=5;switch(e){case 0:fault(&a,true);faulted=true;locked=true;run=false;break;case 1:fault(&a,false);faulted=false;break;case 2:assert(reset(&a)==!faulted);if(!faulted)locked=false;break;case 3:assert(start(&a)==(!faulted&&!locked));if(!faulted&&!locked)run=true;break;default:stop(&a);run=false;break;}assert(a.fault==faulted&&a.locked==locked&&a.run==run);}}puts("3125 histories; 15625 rearm states: PASS");}
