# Exercise 622

Question
Find the index of the closest uint16_t calibration point. Resolve equal-distance ties toward the
smaller value; return n for empty input.
Answer | Core principle
Once lower bound identifies the first element not below the target, only two adjacent
candidates need comparison: the element at the boundary and its predecessor. Every other
point is at least as far away. Handle p=0 and p=n before accessing neighbors. Widen the
operands before distance subtraction; subtract the smaller from the larger. The algorithm
requires nondecreasing order. For duplicates the returned index need not be the first equal
value of the chosen smaller neighbor. Time is logarithmic; extra space is constant.
Design steps
1. Return n immediately for empty input.
2. Find the first calibration point >= target.
3. If the boundary lies at an end, select the only adjacent candidate.
4. Compare nonnegative distances; choose the lower value on a tie.

See the original workbook for worked examples.
