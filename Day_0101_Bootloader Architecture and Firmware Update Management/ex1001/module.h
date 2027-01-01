#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

enum { CAP=32 };
typedef struct { uint8_t data[CAP]; size_t length, used; } Image;
bool begin(Image *i,size_t n);
bool append(Image *i,size_t offset,const uint8_t *a,size_t n);
#endif
