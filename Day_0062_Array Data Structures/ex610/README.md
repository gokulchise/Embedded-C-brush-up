# Exercise 610

Question
Insert an element at any valid position in a fixed-capacity array while preserving order. Derive
the number of shifted elements.
Answer | Core principle
Insertion at position p is valid for 0 <= p <= len when len < capacity. The suffix [p,len) must
move one position right to create a gap. Shift from the highest index toward the lowest so
unread elements are not overwritten. Exactly len-p existing elements move, followed by the
new write. Appending at the end shifts zero elements; insertion at the front shifts len.
Worst-case time is Theta(n), auxiliary space Theta(1).
Design steps
1. Validate length, capacity and insertion position.
2. Starting at len, copy data[i-1] to data[i].
3. Stop once i equals p; write the new value at p.
4. Increment length only after the move.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
