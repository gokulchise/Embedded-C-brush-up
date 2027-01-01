#include "module.h"
#include "demo.h"

typedef enum {OFF,ACTIVE,FAULT} Mode;
typedef struct {Mode mode;bool known,on;uint32_t faults;} Service;
typedef bool (*Write)(void *,bool);
static bool drive(Service *s,Write write,void *ctx,bool on){if(!write(ctx,on)){s->known=false;return false;}s->known=true;s->on=on;return true;}
static void lock(Service *s){if(s->mode!=FAULT&&s->faults<UINT32_MAX)++s->faults;s->mode=FAULT;}
static bool command(Service *s,bool on,bool healthy,Write write,void *ctx){if(s->mode==FAULT)return false;if(!healthy){lock(s);(void)drive(s,write,ctx,false);return false;}if(!drive(s,write,ctx,on)){lock(s);return false;}s->mode=on?ACTIVE:OFF;return true;}
static void trip(Service *s,Write write,void *ctx){lock(s);(void)drive(s,write,ctx,false);}
static bool reset(Service *s,bool healthy,Write write,void *ctx){if(s->mode!=FAULT||!healthy||!drive(s,write,ctx,false))return false;s->mode=OFF;return true;}
typedef struct {bool ok,last;unsigned calls;} Mock;
static bool writer(void *ctx,bool on){Mock *m=ctx;++m->calls;m->last=on;return m->ok;}

void run_demo(void)
{
unsigned checks=0;for(unsigned h=0;h<262144;++h){Service s={OFF,true,false,0};unsigned mode=0,faults=0,k=h;bool known=true,on=false;for(unsigned j=0;j<6;++j){unsigned op=k%8;k/=8;Mock m={op!=2&&op!=4&&op!=6,false,0};unsigned calls=0;bool value=false,ok=false;switch(op){case 0:case 1:case 2:case 7:if(mode!=2){calls=1;value=op==0||op==2;if(op==7){mode=2;++faults;value=false;}else if(op==2){mode=2;++faults;}else{mode=value?1U:0U;ok=true;}if(m.ok){known=true;on=value;}else known=false;}CHECK(command(&s,op==0||op==2,op!=7,writer,&m)==ok);break;case 3:case 4:if(mode!=2)++faults;mode=2;calls=1;if(m.ok){known=true;on=false;}else known=false;trip(&s,writer,&m);break;case 5:case 6:if(mode==2){calls=1;if(m.ok){mode=0;known=true;on=false;ok=true;}else known=false;}CHECK(reset(&s,true,writer,&m)==ok);break;default:CHECK(false);}CHECK((unsigned)s.mode==mode&&s.known==known&&s.on==on&&s.faults==faults&&m.calls==calls);if(calls)CHECK(m.last==value);CHECK(s.mode!=ACTIVE||(s.known&&s.on));++checks;}}Service s={OFF,true,false,UINT32_MAX};Mock m={false,false,0};trip(&s,writer,&m);CHECK(s.faults==UINT32_MAX&&!s.known);CHECK(!reset(&s,false,writer,&m)&&m.calls==1);printf("%u actuator supervisor states; recovery and saturation: PASS\n",checks);
}
