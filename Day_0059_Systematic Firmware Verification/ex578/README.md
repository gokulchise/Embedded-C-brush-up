# Exercise 578 — MC/DC independence pairs for interlock decisions

## Question
For a motor-enable policy A && (B || C), construct a small test set that demonstrates each condition independently affects the decision.

## Explanation
Modified Condition/Decision Coverage (MC/DC) requires evidence that each condition can independently affect the decision outcome. For this simple expression, unique-cause pairs hold the other Boolean inputs constant and flip one input and the output. The four selected vectors are 010, 110, 100 and 101. A changes between 010 and 110; B changes between 100 and 110; C changes between 100 and 101. The program searches these pairs rather than assuming branch coverage proves independence.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_59.pdf, numbered code listings.
