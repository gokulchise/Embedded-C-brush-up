#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

enum { ATTEMPTS=3 };
typedef struct { unsigned confirmed, candidate, left; uint32_t version, candidate_version, token; bool pending,running; } Boot;
typedef enum { RECOVERY, CONFIRMED, TRIAL } Kind;
typedef struct { Kind kind; unsigned slot; uint32_t token; } Choice;
bool stage(Boot *b,unsigned slot,uint32_t version,bool eligible,bool commit_ok);
Choice select_boot(Boot *b,bool confirmed_ok,bool candidate_ok,bool commit_ok);
bool confirm(Boot *b,unsigned slot,uint32_t token,bool healthy,bool commit_ok);
#endif
