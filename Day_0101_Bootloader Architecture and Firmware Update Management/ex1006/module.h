#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

enum { CAP=32 };
typedef enum { IDLE, RECEIVING, READY, FAILED } State;
typedef struct { uint8_t data[CAP]; size_t length, used; uint16_t expected; State state; } Update;
bool start(Update *u,size_t n,uint16_t crc);
bool write_chunk(Update *u,size_t offset,const uint8_t *a,size_t n);
bool finish(Update *u);
void abort_update(Update *u);
uint16_t crc16(uint16_t c,const uint8_t *a,size_t n);
#endif
