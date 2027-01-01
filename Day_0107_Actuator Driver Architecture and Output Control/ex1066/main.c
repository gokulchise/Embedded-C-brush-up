#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned h=0;h<117649;++h){Actuator a={0};assert(command(&a,350));bool active=false,locked=false,running=false;int duty=0,target=350;unsigned code=h;for(unsigned i=0;i<6;++i){unsigned e=code%7;code/=7;switch(e){case 0:fault(&a,true);active=true;locked=true;running=false;duty=0;break;case 1:fault(&a,false);active=false;break;case 2:assert(reset(&a)==!active);if(!active)locked=false;break;case 3:assert(start(&a)==(!locked&&!active));if(!locked&&!active)running=true;break;case 4:stop(&a);running=false;duty=0;break;case 5:assert(command(&a,50));target=50;break;default:if(!running)duty=0;else if(target-duty>100)duty+=100;else if(duty-target>100)duty-=100;else duty=target;assert(step(&a)==duty);break;}assert(a.duty==duty&&a.running==running&&a.locked==locked&&a.fault==active&&a.target==target);}}puts("117649 histories; 705894 actuator states: PASS");}
