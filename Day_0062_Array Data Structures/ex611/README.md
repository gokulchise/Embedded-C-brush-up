# Exercise 611

Question
Remove an element at a validated index, return the removed value and preserve relative order
of the surviving array elements.
Answer | Core principle
Deletion requires p < len. First save the removed element. Move each following element left
one position in increasing index order. Decrement logical length and publish the removed value.
Exactly len-p-1 elements move. The unused physical slot may still contain a stale copy, but it is
no longer part of the sequence. Worst-case time is Theta(n); deleting the last element costs
Theta(1).
Design steps
1. Validate p < len <= capacity and output pointer.
2. Save data[p] locally.
3. Shift later elements left in forward order.
4. Decrease length and return the saved element.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
