# Exercise 613

Question
Remove all samples below a threshold while preserving the order of accepted samples. Avoid
repeatedly shifting the array.
Answer | Core principle
A stable compaction algorithm uses a read index r and a write index w. For every accepted
item, write it to a[w] and increment w. The invariant w <= r ensures that earlier writes never
overwrite a future unread sample. After scanning n items, w is the new logical length. Repeated
individual deletions can require quadratic work; compaction requires Theta(n) time and
constant auxiliary space. The tail is no longer active and need not be cleared.
Design steps
1. Start write index w at zero.
2. Scan each original index r once.
3. For each accepted sample, copy to w and advance w.
4. Return w as the new length.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
