#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { BODY=6, RAW=5 };
typedef enum { MORE, APPLIED, REPLAY, INVALID, CONFLICT } Result;
typedef struct { uint8_t buf[BODY]; size_t n; bool dropping,valid; uint8_t seq,arg,setpoint; uint32_t applied; } Service;
bool build(uint8_t seq,uint8_t arg,uint8_t out[BODY+1]);
Result feed(Service *s,uint8_t b);

#endif
