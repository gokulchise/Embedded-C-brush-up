# Exercise 475 — Run-to-completion dispatch and reentrant posting

## Question
Use a four-event bounded FIFO. A handler can post follow-up events but cannot recursively dispatch. Respect event budget.

## Solution
See main.c. CHECK verifies normal and failure cases. Run the day-level verify.sh or compile all C files in this directory.
