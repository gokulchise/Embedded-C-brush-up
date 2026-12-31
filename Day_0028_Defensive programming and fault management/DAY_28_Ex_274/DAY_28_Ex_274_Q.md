Exercise 274 — DMA Buffer Ownership and Cancellation Acknowledgment

Objective: 
	Prevent the CPU from modifying a buffer while DMA still owns it.

				CPU_OWNED
			CPU may access buffer
					|
				Start DMA
				
				DMA_ACTIVE
		CPU buffer access prohibited
					|
			Request cancellation
			
			CANCEL_PENDING
		Buffer still unavailable to CPU
					|
		Cancellation acknowledged
		
				CPU_OWNED
			Buffer may be reused

Actual output:
	Final buffer byte=50; ownership and cancellation: PASS


Explanation: 
	A cancellation request alone does not guarantee that DMA has stopped accessing memory. Wait for confirmed completion or cancellation acknowledgment.