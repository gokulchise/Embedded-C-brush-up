#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
#define N 4U
typedef struct{uint8_t id;uint32_t tick;uint16_t value;} Sample;
typedef struct{uint8_t id[N];uint32_t tick[N];uint16_t value[N];} Columns;
int main(void){Sample a[N]={{0,100,100},{1,200,200},{2,300,300},{3,400,400}};Columns b={0};
    uint32_t x=0,y=0;for(size_t i=0;i<N;++i){b.id[i]=a[i].id;b.tick[i]=a[i].tick;b.value[i]=a[i].value;x+=a[i].value;}
    for(size_t i=0;i<N;++i){y+=b.value[i];} CHECK(x==y&&x==1000);
    printf("AoS=%zu B SoA=%zu B; sum=%" PRIu32 "\n",sizeof a,sizeof b,y);puts("Equivalent measurements: PASS");}
