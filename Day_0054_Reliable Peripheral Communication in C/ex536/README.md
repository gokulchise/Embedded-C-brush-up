# Exercise 536 — Capstone: Retry-safe request and response manager

## Question / requirements
Simulate a non-idempotent increment command whose first reply is lost. Retry the same ID and payload, replay the cached result, reject conflicts, stop after three attempts and report uncertain outcome if all replies are lost.

## Explanation
The server caches the response before transmission, so replay does not repeat the increment. The client must resolve uncertain results using the same request identity before issuing a newer request. Guarantees are scoped to an uninterrupted session, one outstanding request and serialized execution; no persistence or network authentication is provided.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
