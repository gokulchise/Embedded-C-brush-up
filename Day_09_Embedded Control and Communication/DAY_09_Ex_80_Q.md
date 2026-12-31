Day 9 — Exercise 80: Event Dispatcher

Concepts: Enumerations, function pointers, callback functions and event-driven programming.

1. Objective
Write a C program to dispatch incoming events to their corresponding handler functions using a function pointer lookup table.

2. Input
- Define the following event types:
typedef enum
{
    EVENT_BUTTON_PRESS,
    EVENT_SENSOR_UPDATE,
    EVENT_UART_RX,
    EVENT_FAULT,
    EVENT_COUNT
} Event_t;

- Simulate the following event sequence:
Event_t events[] = {
    EVENT_BUTTON_PRESS,
    EVENT_SENSOR_UPDATE,
    EVENT_UART_RX,
    EVENT_FAULT,
    EVENT_BUTTON_PRESS,
    (Event_t)99
};

3. Visual representation

                                                    Incoming Event 
                                                        |
                                        Event Dispatcher (Validate Event ID)
                                                        |
                                    Function Pointer Table (event_handlesr[event])
                                                        |
                            ----------------------------------------------------------
                            |                  |                |                     | 
                    Button Handler      Sensor Handler      UART Handler        Fault Handler 

- Only the corresponding handler is executed. 

4. Programming requirements

- Implement the following functions:
void ButtonHandler(void);
void SensorHandler(void);
void UARTHandler(void);
void FaultHandler(void);
void EventDispatch(Event_t event);

Conditions:
- Use a function pointer lookup table.
- Validate the event ID before accessing the table.
- Execute the corresponding handler function.
- Handle invalid events and NULL function pointers.
- Maintain valid and invalid event counters.
- Do not use switch-case for event dispatching.
- Do not use dynamic memory allocation.

5. Expected output

Button Press Event Handled
Sensor Update Event Handled
UART Receive Event Handled
Fault Event Handled
Button Press Event Handled
Invalid Event Received

Total Valid Events   : 5
Total Invalid Events : 1

Event Dispatcher Status: COMPLETED

6. Hints
- Define a function pointer type:
typedef void (*EventHandler_t)(void);

- Create a function pointer table:
static EventHandler_t const event_handlers[EVENT_COUNT] = {
    ButtonHandler,
    SensorHandler,
    UARTHandler,
    FaultHandler
};

- Validate the event ID:
if ((uint32_t)event < (uint32_t)EVENT_COUNT)

- Execute the corresponding handler after checking for NULL:
event_handlers[event]();

7. Test cases
Event	                Expected action
EVENT_BUTTON_PRESS	    Execute ButtonHandler
EVENT_SENSOR_UPDATE	    Execute SensorHandler
EVENT_UART_RX	        Execute UARTHandler
EVENT_FAULT	            Execute FaultHandler
EVENT_COUNT	            Invalid event
(Event_t)99	            Invalid event

Time complexity: O(1) per dispatch, excluding handler execution.
Additional auxiliary space: O(1).

Practical embedded applications: 
    GPIO event handling, UART communication, RTOS event processing, sensor notifications and fault management.

Remember: 
    An event dispatcher connects an incoming event to its corresponding handler function.

8. Switch-case vs. Function pointer dispatcher
Parameter	                    Switch-case	                Function pointer table
Dispatch method	                Case selection	            Array indexing
Function call	                Direct	                    Indirect
Scalability	                    More case statements	    More table entries
Lookup complexity	            Compiler dependent	        O(1)
Additional table memory	        Compiler dependent	        O(n)
Callback support	            Possible	                Natural
