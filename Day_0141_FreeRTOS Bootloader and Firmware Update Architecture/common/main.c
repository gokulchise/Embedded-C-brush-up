#include "demo.h"
#ifndef HOST_DOUBLE
static StaticTask_t supervisor_tcb;
static StackType_t supervisor_stack[DEMO_STACK];
static void supervisor(void *arg)
{
    (void)arg;
    run_demo();
    puts("PASS: FreeRTOS demonstration completed");
    fflush(stdout);
    exit(EXIT_SUCCESS); /* POSIX test process only; not MCU firmware. */
}
#endif
int main(void)
{
#ifdef HOST_DOUBLE
    run_demo();
    puts("PASS: host test double (not kernel execution)");
    return 0;
#else
    CHECK(xTaskCreateStatic(supervisor,"supervisor",DEMO_STACK,NULL,3,
                            supervisor_stack,&supervisor_tcb) != NULL);
    vTaskStartScheduler();
    return EXIT_FAILURE;
#endif
}
