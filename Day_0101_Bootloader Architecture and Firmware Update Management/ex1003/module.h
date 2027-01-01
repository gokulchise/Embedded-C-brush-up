#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { uint32_t token; bool active; } Session;
bool open_session(Session *s,uint32_t *token);
bool accepts(const Session *s,uint32_t token);
bool cancel(Session *s,uint32_t token);
#endif
