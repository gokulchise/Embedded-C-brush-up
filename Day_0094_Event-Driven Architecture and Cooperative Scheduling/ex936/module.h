#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

enum { CHANNELS=3, CAP=2 };
typedef struct { uint16_t a[CAP]; size_t head,n; } Queue;
typedef struct { Queue q[CHANNELS]; unsigned streak,next; uint32_t rejected; } Loop;
typedef void (*Handle)(void *,unsigned,uint16_t);
bool post(Loop *l,unsigned ch,uint16_t value);
size_t run(Loop *l,size_t budget,Handle f,void *ctx);
#endif
