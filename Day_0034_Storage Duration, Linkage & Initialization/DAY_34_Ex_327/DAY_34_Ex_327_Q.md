Exercise 327 — Automatic Object Instances and Recursive Lifetime

Objective: 
	Verify that each recursive function invocation has its own automatic local variable.
	
static void visit(unsigned depth,
                  const unsigned *parent)
{
    unsigned local = depth;

    if (parent)
    {
        assert(&local != parent);
        assert(*parent == depth + 1U);
    }

    if (depth != 0U)
        visit(depth - 1U, &local);

    assert(local == depth);
}


Explanation: 
	Each active function invocation has an independent automatic object. Its lifetime ends when execution leaves its associated block.

Actual output:
	Four recursive automatic instances: PASS