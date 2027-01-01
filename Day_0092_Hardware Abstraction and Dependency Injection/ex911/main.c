#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {uint8_t buf[5];size_t n,limit;bool bad;} TxMock;
static size_t write_uart(void *ctx,const uint8_t *a,size_t n){TxMock *m=ctx;if(m->bad)return n+1;size_t k=n<m->limit?n:m->limit;memcpy(m->buf+m->n,a,k);m->n+=k;return k;}
int main(void) {
const uint8_t a[]={1,2,3,4,5};TxMock m={{0},0,2,false};Uart u={write_uart,&m};size_t off=0;assert(send_step(&u,a,5,&off)==TX_PENDING&&off==2);m.limit=0;assert(send_step(&u,a,5,&off)==TX_PENDING&&off==2);m.limit=2;assert(send_step(&u,a,5,&off)==TX_PENDING&&off==4);m.bad=true;assert(send_step(&u,a,5,&off)==TX_ERROR&&off==4);m.bad=false;assert(send_step(&u,a,5,&off)==TX_DONE&&off==5&&!memcmp(a,m.buf,5));puts("Partial write, stall, invalid progress and completion: PASS");
return 0;
}
