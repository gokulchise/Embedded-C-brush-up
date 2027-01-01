# 636 — Capstone: Stable priority ordering of sensor records

Question: Sort a bounded registry by decreasing priority, preserving arrival order for equal priority. Reject invalid priority or excessive count before modifying the list.

Analysis: Insertion sort: O(N^2) worst case, O(1) auxiliary; no heap allocation. Only the active prefix is sorted.

Run the executable to verify all enumerated cases and inspect the example result.
