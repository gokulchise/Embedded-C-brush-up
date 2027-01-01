#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum {OK,AGAIN,IO_ERROR} Status;
typedef struct {Status status;size_t accepted;} Result;
typedef struct {uint8_t wire[8];size_t n;bool fail;} Tx;
static Result send(Tx *t,const uint8_t *p,size_t n){size_t k=n<2?n:2;if(k>sizeof t->wire-t->n)k=sizeof t->wire-t->n;memcpy(t->wire+t->n,p,k);t->n+=k;return (Result){t->fail?IO_ERROR:k==n?OK:AGAIN,k};}
int main(void){Tx t={.fail=true};uint8_t a[]={1,2,3,4,5};size_t pos=0;Result r=send(&t,a,5);pos+=r.accepted;CHECK(r.status==IO_ERROR&&pos==2);t.fail=false;while(pos<sizeof a){r=send(&t,a+pos,sizeof a-pos);CHECK(r.accepted>0);pos+=r.accepted;}CHECK(t.n==5&&!memcmp(t.wire,a,5));puts("Error with 2 accepted bytes; resumed without duplication: PASS");}
