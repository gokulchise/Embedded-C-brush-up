#include "module.h"
#include "demo.h"

typedef struct {uint32_t version;bool verified;} Image;
static int select_image(Image confirmed,Image trial,uint32_t floor,unsigned attempts){
 if(trial.verified&&trial.version>=floor&&trial.version>confirmed.version&&attempts)return 1;
 if(confirmed.verified&&confirmed.version>=floor&&confirmed.version)return 0;
 return -1;
}

void run_demo(void)
{
unsigned cases=0;for(unsigned a=0;a<8;++a)for(unsigned b=0;b<8;++b)for(unsigned f=0;f<8;++f)for(unsigned mask=0;mask<4;++mask)for(unsigned t=0;t<4;++t){
 int expected=-1;if((mask&1)&&a&&a>=f)expected=0;if((mask&2)&&b>a&&b>=f&&t)expected=1;
 CHECK(select_image((Image){a,(mask&1)!=0},(Image){b,(mask&2)!=0},f,t)==expected);++cases;}
printf("%u boot candidate decisions: PASS\n",cases);
}
