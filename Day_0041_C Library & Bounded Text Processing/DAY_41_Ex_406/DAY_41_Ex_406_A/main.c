#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>
typedef struct{unsigned rpm;} Device;
static bool parse(const char *s,size_t n,unsigned *out){char tmp[16];if(!n||n>=sizeof tmp)return false;for(size_t i=0;i<n;++i)if(s[i]<'0'||s[i]>'9')return false;memcpy(tmp,s,n);tmp[n]=0;char *end;errno=0;unsigned long v=strtoul(tmp,&end,10);if(errno==ERANGE||end!=tmp+n||v>3000UL)return false;*out=(unsigned)v;return true;}
static bool service(Device *d,const char *cmd,size_t len,char *out,size_t cap){if(!d||!cmd||!out||!cap)return false;Device next=*d;char tmp[32];int n;
if(len==3&&memcmp(cmd,"GET",3)==0)n=snprintf(tmp,sizeof tmp,"RPM=%u",next.rpm);
else if(len>4&&memcmp(cmd,"SET ",4)==0&&parse(cmd+4,len-4,&next.rpm))n=snprintf(tmp,sizeof tmp,"OK %u",next.rpm);
else return false;
if(n<0||(size_t)n>=sizeof tmp||(size_t)n>=cap)return false;
memcpy(out,tmp,(size_t)n+1);*d=next;return true;}
int main(void){Device d={0};char reply[32]="OLD";assert(service(&d,"SET 1200",8,reply,sizeof reply));puts(reply);assert(service(&d,"GET",3,reply,sizeof reply));puts(reply);assert(!service(&d,"SET 3001",8,reply,sizeof reply));assert(!service(&d,"SET -1",6,reply,sizeof reply));assert(!service(&d,"SET 500",7,reply,3));assert(!service(&d,"GETX",4,reply,sizeof reply));assert(!service(&d,"SET 1\0",6,reply,sizeof reply));assert(d.rpm==1200&&strcmp(reply,"RPM=1200")==0);assert(service(&d,"SET 0",5,reply,sizeof reply)&&d.rpm==0);assert(service(&d,"SET 3000",8,reply,sizeof reply)&&d.rpm==3000);puts("Grammar, bounds, output and state rollback: PASS");}
