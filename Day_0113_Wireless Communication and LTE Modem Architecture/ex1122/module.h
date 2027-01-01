#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef size_t (*Write)(void *,const char *,size_t);
typedef enum { PENDING, DONE, BAD } Result;
typedef struct { const char *data; size_t n, used; } Tx;
Result step(Tx *t, Write f, void *ctx);
#endif
