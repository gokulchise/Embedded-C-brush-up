# Exercise 951 — Nonblocking shared-resource try-lock

## Practical question
Implement and verify nonblocking shared-resource try-lock.

## Requirements and contract
Atomic boolean lock. Acquire uses CAS with acquire ordering; owner releases with release. Only owner may release; no recursive acquisition.

## Complexity
One CAS per try; target lock freedom not assumed.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
