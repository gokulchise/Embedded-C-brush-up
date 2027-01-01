# Exercise 775 — Sliding-window minimum with monotonic deque

**Question:** Produce minimum of every three-sample window in one pass. Store indices in a bounded deque.

**Complexity:** O(N) total time, O(K) active deque entries; this example reserves N slots.

**Verification:** Run the assertion-based test in main.c. See output.txt for recorded host output.

All array pointers must refer to real storage with the specified extent. This is a bounded, serialized teaching model, not a hardware driver.
