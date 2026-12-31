#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { uint8_t buf[4], frame[4]; size_t n, frame_len; bool collecting; unsigned accepted; } Parser;
static void feed(Parser *p,uint8_t byte,bool error)
{
    if(error) { p->collecting=false; p->n=0; return; }
    if(byte==0x7EU) { if(p->collecting && p->n) { memcpy(p->frame,p->buf,p->n); p->frame_len=p->n; ++p->accepted; }
        p->collecting=true; p->n=0; return; }
    if(!p->collecting) return;
    if(p->n==sizeof p->buf) { p->collecting=false; p->n=0; return; }
    p->buf[p->n++]=byte;
}
int main(void)
{
    Parser p={0}; feed(&p,1,false); feed(&p,0x7E,false); feed(&p,0x11,false);
    feed(&p,0,true); feed(&p,0x22,false); feed(&p,0x7E,false);
    for(unsigned i=0;i<5;i++) feed(&p,(uint8_t)i,false);
    feed(&p,0x7E,false); feed(&p,0x33,false); feed(&p,0x44,false); feed(&p,0x7E,false);
    CHECK(p.accepted==1 && p.frame_len==2 && p.frame[0]==0x33 && p.frame[1]==0x44);
    printf("Frame: %02X %02X; error/overflow resync: PASS\n",(unsigned)p.frame[0],(unsigned)p.frame[1]);
}
