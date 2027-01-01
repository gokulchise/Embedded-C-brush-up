#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef enum { NEW, REPLAY, INVALID } Result;
typedef struct { uint8_t data[16]; size_t used; } Stage;
Result chunk(Stage *s,size_t offset,const uint8_t *a,size_t n);
#endif
