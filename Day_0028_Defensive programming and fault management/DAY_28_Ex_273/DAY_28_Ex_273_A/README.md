# Exercise 273: Retry classification and idempotent operations

## Objective
Retry only eligible failed operations within an explicit attempt budget.

## Requirements and explanation
A definite not-sent failure can be retried. An uncertain completion can be retried only if repeating the operation is safe. Permanent failures stop immediately. In a real driver, apply an appropriate timeout/backoff and validate retry eligibility against device semantics.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
