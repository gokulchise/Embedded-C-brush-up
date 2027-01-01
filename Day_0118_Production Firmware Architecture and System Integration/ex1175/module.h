#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef void (*Release)(void *);
typedef enum { RUNNING,DRAINING,STOPPED } State;
typedef struct { State state; unsigned pending; } Service;
bool submit(Service *s);
void shutdown_request(Service *s);
bool complete(Service *s);
bool poll(Service *s,Release release,void *ctx);
#endif
