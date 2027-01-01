#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef bool (*Feed)(void *);
typedef enum { WAIT, FED, INHIBITED, EXPIRED, IO_ERROR, EXHAUSTED } Result;
typedef struct { uint32_t stamp, epoch; unsigned votes; bool failed; } Watchdog;
bool vote(Watchdog *w,unsigned id,uint32_t epoch);
Result service(Watchdog *w,uint32_t now,bool critical,Feed feed,void *ctx);
#endif
