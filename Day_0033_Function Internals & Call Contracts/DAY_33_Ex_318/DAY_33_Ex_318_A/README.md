# Exercise 318 — Array parameter adjustment and minimum extent

**Question:** Use an array parameter with static minimum extent to average four ADC samples. Expose a checked wrapper to reject null or short inputs before calling the minimum-extent function.

**Explanation:** An array parameter is adjusted to a pointer type. The static 4 contract requires at least four accessible elements on every call; it is not a runtime check. Supply the actual length separately.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
