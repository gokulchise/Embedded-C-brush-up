#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint32_t tick; int32_t reading; } Sample;
int main(void) {
    const Sample source={100U,-365};
    void *storage=malloc(sizeof source); if (!storage) { fputs("Allocation failed\n",stderr); return EXIT_FAILURE; }
    memcpy(storage,&source,sizeof source);
    Sample *sample=storage;
    assert(sample->tick==100U&&sample->reading==-365);
    sample->reading=400;
    printf("Typed allocation: tick=%" PRIu32 " reading=%" PRId32 "\n",sample->tick,sample->reading);
    assert(source.reading==-365);
    free(storage); sample=NULL; storage=NULL;
    puts("Effective type and ownership: PASS");
}
