Exercise 324 — Nested Callback Calls and Reentrancy Policy

Objective: 
	Prevent recursive execution of the same callback dispatcher while permitting calls to independent dispatcher instances.
	
static bool dispatch(Dispatcher *d)
{
    if (!d || !d->fn || d->busy)
        return false;

    d->busy = true;

    d->fn(d, d->ctx);

    d->busy = false;

    return true;
}


Actual output:
	Nested calls=2; same-instance rejections=2
	Reentrancy policy: PASS


Explanation: 
	A per-instance busy flag prevents unsupported reentry. It is not a thread-synchronization mechanism.

Application: 
	Event dispatchers, callback-based communication drivers and state machines.