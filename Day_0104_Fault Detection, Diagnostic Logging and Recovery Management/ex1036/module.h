#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

enum { N=3, CAP=4 };
typedef struct { unsigned id; uint32_t tick; } Event;
typedef struct {
    unsigned active; uint8_t count[N]; bool locked, first_valid;
    Event first, log[CAP]; unsigned head,n; uint32_t lost;
} Supervisor;
bool input(Supervisor *s,unsigned id,bool on,uint32_t tick);
bool authorize_reset(Supervisor *s,bool authorized);
bool permitted(const Supervisor *s);
bool log_read(const Supervisor *s,unsigned i,Event *out);
#endif
