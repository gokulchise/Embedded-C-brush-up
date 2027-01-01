#ifndef EX1046_MODULE_H
#define EX1046_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

enum { CHANNELS=3, PERIOD=10 };
typedef bool (*Read)(void *,unsigned,uint16_t *);
typedef struct {uint16_t raw;uint32_t stamp;uint8_t failures;bool valid;} Sample;
typedef struct {Sample ch[CHANNELS];uint32_t last;unsigned next;} Service;
typedef enum { IDLE, OK, ERROR } Status;
Status step(Service *s,uint32_t now,Read read,void *ctx);
bool latest(const Service *s,unsigned ch,uint32_t now,uint32_t age,uint16_t *out);
#endif
