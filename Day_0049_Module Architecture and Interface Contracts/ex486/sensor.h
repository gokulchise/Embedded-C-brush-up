#ifndef SENSOR_H
#define SENSOR_H
#include <stdbool.h>
#include <stdint.h>
typedef struct {uint32_t period,freshness;} Config;
typedef struct {void *ctx;uint32_t (*now)(void *);bool (*read)(void *,int32_t *);} Backend;
typedef enum {NOT_DUE,UPDATED,READ_FAILED,INVALID} PollResult;
typedef struct {Config cfg;Backend io;uint32_t attempt,stamp;int32_t value;bool attempted,valid,initialized;} Sensor;
bool Sensor_Init(Sensor *s,Config cfg,Backend io);
bool Sensor_Configure(Sensor *s,Config cfg);
PollResult Sensor_Poll(Sensor *s);
bool Sensor_Get(const Sensor *s,int32_t *out);
#endif
