#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned h=0;h<117649;++h){Supervisor s={0};unsigned code=h;bool ok=false,lock=false,run=false;unsigned cap=0,duty=0;for(unsigned j=0;j<6;++j){unsigned e=code%7;code/=7;switch(e){case 0:observe(&s,true,350,60,false);ok=true;cap=1000;break;case 1:observe(&s,true,350,75,false);ok=true;cap=500;if(duty>cap)duty=cap;break;case 2:observe(&s,true,350,60,true);ok=false;lock=true;run=false;cap=0;duty=0;break;case 3:assert(reset(&s)==(ok&&lock));if(ok&&lock){lock=false;run=false;duty=0;}break;case 4:assert(start(&s)==(ok&&!lock));if(ok&&!lock)run=true;break;case 5:stop(&s);run=false;duty=0;break;default:assert(command(&s,800)==(ok&&!lock&&run));if(ok&&!lock&&run)duty=cap<800?cap:800;break;}assert(s.healthy==ok&&s.locked==lock&&s.running==run&&s.limit==cap&&s.duty==duty);}}Supervisor s={0};observe(&s,false,350,50,false);assert(s.locked&&!start(&s));observe(&s,true,401,50,false);assert(!s.healthy);observe(&s,true,350,90,false);assert(!s.healthy);puts("117649 histories; 705894 permission states: PASS");}
