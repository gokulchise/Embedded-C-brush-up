#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef bool (*Read)(void *,int32_t *);
static bool convert(Read read,void *ctx,int32_t *out){if(!read||!out)return false;int32_t mv=0;if(!read(ctx,&mv)||mv<0||mv>INT32_MAX/1000)return false;*out=mv*1000;return true;}
static bool mock(void *ctx,int32_t *out){if(!ctx)return false;*out=*(int32_t *)ctx;return true;}
int main(void){int32_t v=1650,out=0;CHECK(convert(mock,&v,&out)&&out==1650000);v=INT32_MAX;CHECK(!convert(mock,&v,&out)&&out==1650000);v=-1;CHECK(!convert(mock,&v,&out));CHECK(!convert(mock,NULL,&out));puts("1650 mV -> 1650000 uV; failure rollback: PASS");}
