#ifndef EX1056_MODULE_H
#define EX1056_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct {uint16_t gain;int16_t offset;uint16_t low,high;} Config;
typedef struct {uint16_t raw,mv,filtered;bool alarm;} Reading;
typedef struct {Config cfg;uint16_t history[3];unsigned n,next;Reading latest;bool valid,ready;} Service;
bool init(Service *s,Config c);
bool feed(Service *s,uint16_t raw);
bool snapshot(const Service *s,Reading *out);
#endif
