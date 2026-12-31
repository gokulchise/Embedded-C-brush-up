/* Exercise 286: Capstone: Latched-fault motor permission supervisor */
#include "fault.h"
#include <assert.h>
#include <stdio.h>

typedef struct {
    Fault faults;
    Qual qualification;
    Freeze snapshot;
    bool request;
} Motor;

static bool motor_permitted(const Motor *m, bool fresh, bool interlock)
{
    return permit(m->request, true, fresh, interlock, m->faults.latched);
}

static void sample(Motor *m, bool bad, uint32_t now, int32_t reading)
{
    bool trip = qualify(&m->qualification, bad, 3, 2);
    fault_update(&m->faults, trip ? 1U : 0U);
    capture(&m->snapshot, now, m->faults.active, reading);
    if (m->faults.latched) m->request = false;
}

int main(void)
{
    Motor m = {0};
    assert(!motor_permitted(&m, false, true));
    m.request = true;
    assert(motor_permitted(&m, true, true));
    for (uint32_t i = 0; i < 3; ++i) sample(&m, true, i, 850);
    assert(!motor_permitted(&m, true, true));
    assert(m.snapshot.valid && m.snapshot.time == 2);
    fault_clear(&m.faults, 1);
    assert(m.faults.latched == 1);
    for (uint32_t i = 3; i < 5; ++i) sample(&m, false, i, 400);
    assert(!m.faults.active && m.faults.latched);
    assert(!motor_permitted(&m, true, true));
    fault_clear(&m.faults, 1);
    assert(!motor_permitted(&m, true, true));
    m.request = true;
    assert(motor_permitted(&m, true, true));
    puts("Startup inhibited; trip latched; clear then new command: PASS");
    return 0;
}
