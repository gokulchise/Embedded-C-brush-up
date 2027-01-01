#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { SYNC, LENGTH, PAYLOAD } State;
typedef struct { State state; uint8_t a[8]; size_t n,want; uint32_t stamp; } Parser;
bool feed(Parser *p,uint8_t b,uint32_t now,size_t *len);

#endif
