# Day 78

Newly designed continuation of Level 4. C11 host examples, assertions enabled. Run `sh verify.sh` on Linux/WSL with GCC and sanitizer support. No physical MCU testing.

- 767: Prefix-sum interval query — O(N) preprocessing and storage, O(1) query.
- 768: Prefix XOR interval checksum — O(N) build, O(1) query.
- 769: Difference array for batched calibration updates — O(1) per update, O(N) materialization, O(N) storage.
- 770: Two-dimensional prefix sum — O(RC) preprocessing/storage, O(1) query.
- 771: Fenwick tree point update and range sum — O(log N) update/query, O(N) storage.
- 772: Fenwick cumulative-frequency selection — O(log N) selection; O(N) storage.
- 773: Segment tree range minimum — O(log N) update/query; O(N) storage.
- 774: Sparse table immutable range minimum — O(N log N) preprocessing and storage; O(1) query.
- 775: Sliding-window minimum with monotonic deque — O(N) total time, O(K) active deque entries; this example reserves N slots.
- 776: Capstone: Dynamic telemetry interval statistics — O(log N) update/query, O(N) memory.
