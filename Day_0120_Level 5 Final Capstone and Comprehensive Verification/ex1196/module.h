#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { OFF,STOPPED,RUNNING,FAULT } Mode;
typedef struct { uint16_t low,high; } Config;
typedef bool (*Read)(void *,uint16_t *);
typedef bool (*Write)(void *,bool);
typedef struct { Read read; Write write; void *ctx; } Ports;
typedef struct {
    Config cfg; Ports io; Mode mode;
    bool valid,known,on; uint16_t raw;
    uint32_t stamp,last,faults;
} Node;
bool init(Node *n,Config cfg,Ports io,uint32_t now);
bool start(Node *n,uint32_t now);
void stop(Node *n);
bool reset(Node *n,uint32_t now,bool healthy);
void step(Node *n,uint32_t now,bool trip);
bool telemetry(const Node *n,uint32_t now,uint8_t out[5]);
#endif
