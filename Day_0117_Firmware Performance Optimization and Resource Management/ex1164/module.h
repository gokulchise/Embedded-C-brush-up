#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint8_t data[8]; unsigned head,n; } Queue;
bool drain(Queue *q,unsigned budget,uint8_t *out,unsigned cap,unsigned *count);
#endif
