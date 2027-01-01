# Exercise 359 — Measure spacing with nextafterf and ULP distance

## Question
Measure the gap between neighboring floats and implement an integer ULP distance for finite binary32 values with signed zeros treated as equal.

## Explanation
Map positive words to increasing keys and negative words to decreasing-magnitude keys around the common zero key. ULP distance is the absolute difference.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
