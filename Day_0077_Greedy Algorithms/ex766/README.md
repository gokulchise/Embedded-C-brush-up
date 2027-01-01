# Exercise 766 — Capstone: Maximum nonoverlapping diagnostic jobs

**Question:** Choose maximum number of compatible equal-benefit jobs; validate intervals and preserve output on failure. Exhaustively compare small inputs to subset oracle.

**Complexity:** O(N^2) time; O(N) scratch, bounded at 4 jobs.

**Verification:** Run the assertion-based test in main.c. See output.txt for recorded host output.

All array pointers must refer to real storage with the specified extent. This is a bounded, serialized teaching model, not a hardware driver.
