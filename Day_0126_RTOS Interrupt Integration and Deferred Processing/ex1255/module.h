#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef bool (*Read)(void *,uint8_t *);
typedef void (*Consume)(void *,uint8_t);
unsigned drain(unsigned budget,Read read,Consume consume,void *ctx);
#endif
