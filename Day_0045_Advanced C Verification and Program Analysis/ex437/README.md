# Exercise 437 — Always-on test checks and release-build contracts

**Question:** Write a check macro that remains active with NDEBUG; verify both success and intentional failure.

**Explanation:** CHECK evaluates its expression once and exits with a diagnostic on failure. Build with -DNDEBUG to verify release behavior.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
