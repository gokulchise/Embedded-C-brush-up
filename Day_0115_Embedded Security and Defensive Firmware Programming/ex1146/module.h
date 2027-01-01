#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Verify)(void *,const uint8_t *,size_t,const uint8_t *,size_t);
typedef struct { uint32_t seq; uint8_t value; } Config;
typedef bool (*Commit)(void *,Config);
typedef enum { APPLIED, INVALID, AUTH_FAIL, REPLAY, STORE_FAIL } Result;
Result apply(Config *s,const uint8_t *a,size_t n,const uint8_t *tag,size_t m,Verify verify,Commit commit,void *ctx);
#endif
