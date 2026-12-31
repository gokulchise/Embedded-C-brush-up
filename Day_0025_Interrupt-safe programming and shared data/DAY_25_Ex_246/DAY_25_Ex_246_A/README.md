# Exercise 246: Capstone: Bounded stable priority event dispatcher

Objective: Implement a fixed-capacity binary heap of events ordered by priority (lower number first), then arrival sequence. Reject sequence overflow and full queue; preserve FIFO order within equal priority.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise` (keep assertions enabled).
