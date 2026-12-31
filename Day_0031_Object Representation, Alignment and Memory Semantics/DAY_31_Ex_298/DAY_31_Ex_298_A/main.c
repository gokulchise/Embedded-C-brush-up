#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint8_t id; uint32_t tick; uint16_t value; } A;
typedef struct { uint32_t tick; uint16_t value; uint8_t id; } B;
int main(void) {
    A a[2]={{0}}; B b[2]={{0}};
    printf("A: offsets=%zu,%zu,%zu size=%zu alignment=%zu stride=%zu\n",offsetof(A,id),offsetof(A,tick),offsetof(A,value),sizeof(A),_Alignof(A),sizeof a/2);
    printf("B: offsets=%zu,%zu,%zu size=%zu alignment=%zu stride=%zu\n",offsetof(B,tick),offsetof(B,value),offsetof(B,id),sizeof(B),_Alignof(B),sizeof b/2);
    assert(offsetof(A,tick)%_Alignof(uint32_t)==0); assert(sizeof(A)%_Alignof(A)==0); assert(sizeof(B)%_Alignof(B)==0);
    puts("Layout checks: PASS");
}
