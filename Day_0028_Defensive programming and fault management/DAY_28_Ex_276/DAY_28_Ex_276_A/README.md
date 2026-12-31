# Exercise 276: Capstone: Nonblocking sensor transaction supervisor

## Objective
Integrate nonblocking requests, wrap-safe timeouts, bounded retry and stale completion rejection.

## Requirements and explanation
Start a simulated request with a nonzero timeout below half-range and an attempt budget. Polling starts cancellation on timeout; only a matching quiescence acknowledgment permits a retry. The read is assumed idempotent. A valid matching completion updates the last good measurement; failure preserves it. All callbacks are serialized by the caller. A missing cancellation acknowledgment leaves the device quarantined; platform recovery must establish quiescence before reuse. Poll at least once before a full tick wrap.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.

Timeout priority is defined by event processing order: poll the current clock before delivering completions when deadline-first behavior is required. The simulated supervisor does not issue real transport or cancellation commands.
