# Day29 — C Programming Mastery

Each exercise is a complete runnable program with the accompanying shared header/module. Keep assertions enabled. Host simulation only. Run `sh verify.sh` from this directory.

- 277: Active conditions and latched fault history
- 278: Asymmetric sample-based fault qualification
- 279: Fault severity and deterministic priority selection
- 280: First-fault freeze-frame diagnostic capture
- 281: Saturating diagnostic counters and edge counting
- 282: Rollover-safe timed fault qualification
- 283: Bounded recovery attempts and exponential backoff
- 284: Fail-closed actuator command interlock
- 285: Windowed task-health voting for watchdog supervision
- 286: Capstone: Latched-fault motor permission supervisor

## Requirements and implementation notes

- 277: Track active and latched bit masks separately; clear only inactive fault history.
- 278: Require three consecutive bad samples to assert a fault and two consecutive good samples to clear it; reset the counter on a contrary sample.
- 279: Prioritize critical over major over minor; resolve equal severity by the lowest ID.
- 280: Capture time, fault mask and measurement at the first nonzero fault; preserve until the capture is explicitly reinitialized.
- 281: Count rising fault edges and saturate at UINT32_MAX.
- 282: Qualify a continuous bad input after 20 ms using unsigned elapsed tick subtraction.
- 283: Permit four recovery attempts with 100/200/400 ms delays between attempts. A zero-initialized recovery object starts immediately.
- 284: Permit a command only when all four prerequisites are true and no fault is present.
- 285: Evaluate task votes every 100 ms; require all specified bits and reject missed windows. Calls that return false before a window ends do not authorize a watchdog refresh. This model assumes serialized, timely polling and vote collection.
- 286: Combine qualification, fault latching, freeze-frame capture and motor permission. Clearing an inactive fault does not itself issue a new run command. The freshness/interlock inputs are external predicates, not physical motor circuitry.

Each program uses fault.h. Compile an individual example with:

    gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror ex277.c -o ex277
    ./ex277

All structures are initialized by their caller. Unsigned elapsed-time calculations assume observation within a single full counter wrap. No physical watchdog or motor is controlled. This is not a safety-certified design.
