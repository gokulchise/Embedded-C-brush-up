# Exercise 534 — Round-robin bus admission and bounded ownership

## Question / requirements
Admit one of three ready clients at a time with a rotating cursor. Require owner release before granting another lease. Mark expired ownership as blocked until quiescence.

## Explanation
Expiration is not permission to reassign active hardware. Ownership remains blocked until confirmed quiescence. This example uses single-threaded serialized calls and does not implement generation-tagged releases.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
