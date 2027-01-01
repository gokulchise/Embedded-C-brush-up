# Exercise 761 — Earliest-deadline-first offline job ordering

**Question:** Minimize maximum lateness for jobs all available at time zero, on a single nonpreemptive processor.

**Complexity:** O(N^2) sort; O(1) extra space.

**Verification:** Run the assertion-based test in main.c. See output.txt for recorded host output.

All array pointers must refer to real storage with the specified extent. This is a bounded, serialized teaching model, not a hardware driver.
