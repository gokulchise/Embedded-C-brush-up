#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint8_t *a; size_t cap,pos; } Writer;
bool append(Writer *w,uint8_t tag,uint16_t v);

#endif
