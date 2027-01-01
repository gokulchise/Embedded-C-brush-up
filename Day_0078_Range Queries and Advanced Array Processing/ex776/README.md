# Exercise 776 — Capstone: Dynamic telemetry interval statistics

**Question:** Maintain eight ADC samples with point assignment and transactional range sum/min/max queries. Reject invalid sample or range without changing outputs.

**Complexity:** O(log N) update/query, O(N) memory.

**Verification:** Run the assertion-based test in main.c. See output.txt for recorded host output.

All array pointers must refer to real storage with the specified extent. This is a bounded, serialized teaching model, not a hardware driver.
