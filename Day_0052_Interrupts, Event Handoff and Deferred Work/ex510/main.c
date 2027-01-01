#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
static void ack(unsigned *reg, unsigned mask)
{
    *reg &= ~mask;
}
int main(void)
{
    unsigned status=1;
    unsigned observed=status;
    status|=2;
    ack(&status, observed);
    CHECK(status==2);
    status|=2;
    ack(&status, 2);
    CHECK(status==0);
    puts("Late distinct flag preserved; repeated same flag coalesced: PASS");
}
