#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char name[12]; int32_t reading; } Snapshot;
static Snapshot capture(int32_t reading) {
    Snapshot local={"TEMP",reading}; return local;
}
int main(void) {
    Snapshot a=capture(365); Snapshot b=a; b.reading=400; b.name[0]='X';
    assert(a.reading==365&&strcmp(a.name,"TEMP")==0);
    printf("Original=%s:%" PRId32 "; copy=%s:%" PRId32 "\n",a.name,a.reading,b.name,b.reading);
    puts("Owned snapshot independence: PASS");
}
