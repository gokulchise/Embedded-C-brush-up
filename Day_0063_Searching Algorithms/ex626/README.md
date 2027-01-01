# Exercise 626

Question
Design an inclusive timestamp-range query over a fixed sensor log with duplicate timestamps.
Return a half-open view, reject reversed limits without changing output, and verify against a
linear oracle.
Answer | Core principle
A log sorted by ordinary nondecreasing timestamps supports fast interval queries. Lower bound
locates the first timestamp >= start and upper bound locates the first timestamp > end. The
returned view includes every record whose timestamp is inside the requested closed interval. A
zero-length range means no matches. A reversed request is invalid, so publish no new view.
Search uses O(log(n+1)) time and O(1) additional storage; iterating over results takes O(k)
extra time. The view borrows the log and is valid only while its contents and order remain
unchanged.
Design steps
1. Validate start <= end before performing searches.
2. Use separate comparison predicates for the lower and upper boundaries.
3. Build a local Range and publish only after validation.
4. Compare endpoints and membership with an independent linear scan.

See the original workbook for worked examples.
