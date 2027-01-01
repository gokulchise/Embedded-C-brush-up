# Exercise 581 — Safety invariant versus bounded progress property

## Question
Check a control model for two independent properties: output must never be ON while unsafe, and a valid request must eventually produce ON within a bounded number of steps.

## Explanation
A safety property excludes forbidden observations. A progress property requires a desired event to occur under stated assumptions. A controller that always remains OFF satisfies the safety invariant but fails useful progress. For this toy controller, a continuously safe request must turn output ON within three service steps. Test all delays from zero through five and demonstrate why a safety-only test is incomplete. A finite bound is verifiable on finite traces; unbounded liveness is a different property.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_59.pdf, numbered code listings.
