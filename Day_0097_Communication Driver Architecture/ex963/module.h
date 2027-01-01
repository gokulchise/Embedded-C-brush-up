#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { SUCCESS, NO_EFFECT, UNCERTAIN, PERMANENT } Outcome;
typedef Outcome (*Attempt)(void *);
Outcome execute(Attempt f,void *ctx,bool idempotent,unsigned *attempts);

#endif
