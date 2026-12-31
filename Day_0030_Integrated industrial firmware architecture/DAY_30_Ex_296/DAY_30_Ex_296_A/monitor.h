#ifndef MONITOR_H
#define MONITOR_H
#include "node.h"
typedef struct {Config config; Cache cache; Control control; Mail mail; Events events; uint32_t now, last_sample; unsigned handled; bool sampled, relay;} Node;
void Node_Init(Node *n);
bool Node_Config(Node *n,Config c);
bool Node_Due(const Node *n);
bool Node_Sample(Node *n,uint16_t raw);
void Node_Command(Node *n,Command c);
void Node_Poll(Node *n,uint32_t now);
#endif
