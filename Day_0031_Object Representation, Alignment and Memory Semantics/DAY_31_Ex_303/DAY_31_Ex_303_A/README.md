# Exercise 303 — Effective type and typed allocated storage

**Objective:** Allocate suitably aligned storage, establish a struct effective type by memcpy from an existing struct, access via compatible type, free exactly once.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run `./exercise` with assertions enabled. See output.txt for actual host output.
