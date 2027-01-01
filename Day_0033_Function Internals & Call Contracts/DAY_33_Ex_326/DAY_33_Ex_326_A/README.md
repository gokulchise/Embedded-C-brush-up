# Exercise 326 — Capstone: Typed command dispatch and transactional state

**Question:** Implement a command dispatcher for a simulated motor with typed command payloads, validated handler table, START/STOP/configure commands, and transactional updates. Reject invalid tags, out-of-range speed, configuration changes while running, and START before configuration.

**Explanation:** Each command carries a tag and union payload. The tag selects a compatible handler. Handlers modify a local candidate state, which is committed only on success. The caller initializes the state and provides the correct union member for the selected tag. This is single-threaded simulation, not safety-certified actuator firmware.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
