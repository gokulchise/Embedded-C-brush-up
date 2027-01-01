#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#ifdef BAD_EXTENT
#define CFG_VALUE_LEN 3
#else
#define CFG_VALUE_LEN 2
#endif
#define FIELDS(X) X(VERSION,0,1) X(ID,1,1) X(VALUE,2,CFG_VALUE_LEN) X(CHECK,4,1)
#define DECL(n,o,w) enum {n##_OFF=o,n##_LEN=w};
FIELDS(DECL)
#define SIZE 5
#define EXTENT(n,o,w) _Static_assert((w)>0 && (o)>=0 && (o)<SIZE && (w)<=SIZE-(o),"field extent");
FIELDS(EXTENT)
_Static_assert(VERSION_OFF+VERSION_LEN==ID_OFF && ID_OFF+ID_LEN==VALUE_OFF && VALUE_OFF+VALUE_LEN==CHECK_OFF && CHECK_OFF+CHECK_LEN==SIZE,"layout gap/overlap");
int main(void){uint8_t packet[SIZE]={0};packet[VERSION_OFF]=1;packet[ID_OFF]=2;packet[VALUE_OFF]=0x12;packet[VALUE_OFF+1]=0x34;for(size_t i=0;i<CHECK_OFF;++i)packet[CHECK_OFF]^=packet[i];assert(packet[CHECK_OFF]==0x25U);for(size_t i=0;i<SIZE;++i)printf("%02X%s",(unsigned)packet[i],i+1==SIZE?"\n":" ");puts("Protocol layout: PASS");}
