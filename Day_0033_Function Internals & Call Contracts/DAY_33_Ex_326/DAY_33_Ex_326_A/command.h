#ifndef COMMAND_H
#define COMMAND_H
#include <stdbool.h>
typedef enum {CMD_CONFIG,CMD_START,CMD_STOP,CMD_COUNT} CommandId;
typedef struct {CommandId id;union {unsigned rpm;unsigned none;} payload;} Command;
typedef struct {unsigned speed;bool running;} Motor;
typedef enum {OK,INVALID_ARGUMENT,INVALID_COMMAND,INVALID_VALUE,INVALID_STATE} Status;
Status Dispatch(Motor *m,Command c);
#endif
