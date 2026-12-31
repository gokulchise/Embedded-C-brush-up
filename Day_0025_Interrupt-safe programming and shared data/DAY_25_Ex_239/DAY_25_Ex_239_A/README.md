# Exercise 239: Stable merge of two sorted sample streams

Objective: Merge sorted timestamped samples into a separate bounded output buffer; ties favor the left stream and insufficient capacity leaves output untouched.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise` (keep assertions enabled).
