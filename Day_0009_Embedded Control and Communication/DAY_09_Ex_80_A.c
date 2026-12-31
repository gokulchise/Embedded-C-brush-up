
#include <stdio.h>
#include <stdint.h>

/* Define event types */
typedef enum
{
    EVENT_BUTTON_PRESS,
    EVENT_SENSOR_UPDATE,
    EVENT_UART_RX,
    EVENT_FAULT,
    EVENT_COUNT
} Event_t;

/* Define function pointer type */
typedef void (*EventHandler_t)(void);

/* Event counters */
static uint32_t valid_count = 0U;
static uint32_t invalid_count = 0U;

/* Button event handler */
void ButtonHandler(void)
{
    printf("Button Press Event Handled\n");
}

/* Sensor event handler */
void SensorHandler(void)
{
    printf("Sensor Update Event Handled\n");
}

/* UART event handler */
void UARTHandler(void)
{
    printf("UART Receive Event Handled\n");
}

/* Fault event handler */
void FaultHandler(void)
{
    printf("Fault Event Handled\n");
}

/* Function pointer lookup table */
static EventHandler_t const event_handlers[EVENT_COUNT] = {
    ButtonHandler,
    SensorHandler,
    UARTHandler,
    FaultHandler
};

/* Event dispatcher */
void EventDispatch(Event_t event)
{
    /* Validate event ID */
    if ((uint32_t)event >= (uint32_t)EVENT_COUNT)
    {
        invalid_count++;
        printf("Invalid Event Received\n");
        return;
    }

    /* Validate function pointer */
    if (event_handlers[event] == NULL)
    {
        invalid_count++;
        printf("Invalid Event Handler\n");
        return;
    }

    /* Execute corresponding handler */
    event_handlers[event]();

    valid_count++;
}

/* Main function */
int main(void)
{
    Event_t events[] = {
        EVENT_BUTTON_PRESS,
        EVENT_SENSOR_UPDATE,
        EVENT_UART_RX,
        EVENT_FAULT,
        EVENT_BUTTON_PRESS,
        (Event_t)99
    };

    uint16_t length = sizeof(events) /
                      sizeof(events[0]);

    /* Dispatch incoming events */
    for (uint16_t i = 0U; i < length; i++)
    {
        EventDispatch(events[i]);
    }

    printf("\nTotal Valid Events   : %lu\n",
           (unsigned long)valid_count);

    printf("Total Invalid Events : %lu\n",
           (unsigned long)invalid_count);

    printf("\nEvent Dispatcher Status: COMPLETED\n");

    return 0;
}
