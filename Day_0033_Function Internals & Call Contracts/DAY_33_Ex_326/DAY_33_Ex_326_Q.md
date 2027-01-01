Exercise 326 — Capstone: Typed Command Dispatch and Transactional State

Objective: 
	Develop a modular motor command controller using typed command payloads, compatible function pointers and transactional state updates.
	
1. Application requirements
-Command					Requirement
CONFIG						Configure motor speed between 1 and 3000 RPM
START						Start only after valid configuration
STOP						Stop the motor
Invalid command				Reject
Configure while running		Reject
Invalid speed				Preserve existing configuration

2. Complete project structure
ex326/
├── command.h
├── command.c
├── main.c
├── check.h
├── README.md
└── output.txt


3. Command and state definitions
typedef enum
{
    CMD_CONFIG,
    CMD_START,
    CMD_STOP,
    CMD_COUNT

} CommandId;

typedef struct
{
    CommandId id;

    union
    {
        unsigned rpm;
        unsigned none;

    } payload;

} Command;

typedef struct
{
    unsigned speed;
    bool running;

} Motor;


4. Function-pointer dispatch table
typedef Status (*Handler)(
    Motor *,
    const Command *);

static const Handler handlers[] = {
    [CMD_CONFIG] = configure,
    [CMD_START]  = start,
    [CMD_STOP]   = stop
};


5. Transactional command execution
Status Dispatch(Motor *m, Command c)
{
    if (!m)
        return INVALID_ARGUMENT;

    if ((uintmax_t)c.id >=
        (uintmax_t)CMD_COUNT)
        return INVALID_COMMAND;

    Handler h = handlers[(size_t)c.id];

    if (!h)
        return INVALID_COMMAND;

    Motor candidate = *m;

    Status result = h(&candidate, &c);

    if (result == OK)
        *m = candidate;

    return result;
}



6. Application verification
-Operation						Result		Motor state
START before configuration		Rejected	OFF
CONFIG 1200 RPM					Accepted	OFF
START							Accepted	ON
CONFIG 500 RPM while running	Rejected	ON
STOP							Accepted	OFF
CONFIG 0 RPM					Rejected	OFF
CONFIG 3000 RPM					Accepted	OFF
CONFIG 3001 RPM					Rejected	OFF

Actual output:
	RUNNING at 1200 RPM
	Typed commands and transactional state: PASS