#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Qualified hysteretic alarm latch */
typedef struct{bool active,latched;unsigned run;} Alarm;
static void step(Alarm *a,unsigned v){bool qualifies=a->active?v<=40:v>=60;if(!qualifies){a->run=0;return;}++a->run;if(a->run==(a->active?2U:3U)){a->active=!a->active;a->run=0;if(a->active)a->latched=true;}}
static bool ack(Alarm *a){if(a->active)return false;a->latched=false;return true;}

int main(void)
{
for(unsigned m=0;m<6561;m++){unsigned x=m;Alarm a={0};bool active=false,latched=false;unsigned run=0;for(unsigned i=0;i<8;i++){unsigned v=30+20*(x%3);x/=3;bool qualifies=active?v<=40:v>=60;if(qualifies)++run;else run=0;if(!active&&run==3){active=true;latched=true;run=0;}else if(active&&run==2){active=false;run=0;}step(&a,v);assert(a.active==active&&a.latched==latched&&a.run==run);}assert(ack(&a)==!active);assert(a.latched==(active&&latched));}puts("6561 alarm histories; 52488 states; acknowledge: PASS");
return 0;
}
