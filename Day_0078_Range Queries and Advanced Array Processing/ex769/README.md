# Exercise 769 — Difference array for batched calibration updates

**Question:** Apply bounded signed increments to half-open ranges, then materialize final values.

**Complexity:** O(1) per update, O(N) materialization, O(N) storage.

**Verification:** Run the assertion-based test in main.c. See output.txt for recorded host output.

All array pointers must refer to real storage with the specified extent. This is a bounded, serialized teaching model, not a hardware driver.
