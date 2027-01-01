# Exercise 685 — Bounded string-key command lookup

## Practical question
Hash explicit byte spans; resolve collisions by exact length and byte comparison, not hash equality.

## Complexity
O(L+N L) worst-case for N command names of length at most L.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
