#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct {unsigned a,b;bool known;} Device;
typedef struct {unsigned a,b;bool second_fail,rollback_fail;} Hardware;
static bool apply(Device *d,Hardware *h,unsigned a,unsigned b){if(!d->known)return false;h->a=a;if(h->second_fail){/* completion is uncertain: second write may have happened */h->b=b;if(h->rollback_fail){d->known=false;return false;}h->a=d->a;h->b=d->b;return false;}h->b=b;d->a=a;d->b=b;return true;}
static void reconcile(Device *d,const Hardware *h){*d=(Device){h->a,h->b,true};}
int main(void){Device d={1,2,true};Hardware h={1,2,true,false};CHECK(!apply(&d,&h,3,4)&&d.known&&h.a==1&&h.b==2);h.rollback_fail=true;CHECK(!apply(&d,&h,3,4)&&!d.known&&d.a==1&&h.a==3&&h.b==4);CHECK(!apply(&d,&h,5,6)&&h.a==3);reconcile(&d,&h);CHECK(d.known&&d.a==3&&d.b==4);h.second_fail=false;CHECK(apply(&d,&h,5,6));puts("Compensation, unknown-state blocking, reconciliation: PASS");}
