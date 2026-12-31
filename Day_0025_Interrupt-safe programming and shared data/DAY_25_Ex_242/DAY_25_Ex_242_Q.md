Exercise 242 — Bounded Binary Min-Heap and Priority Extraction

Objective: 
	Implement a fixed-capacity priority queue using a binary min-heap.
	
Illustrative min-heap: the minimum element is always at the root:
					
							-3
					 ________|__________
				    |					|
					0					2
			 _______|_______  	 _______|_______
			|				|	|				|
			5				1	7				8
			
Actual extraction output:
	-3 0 1 2 2 5 7 8
	Heap full/empty/order: PASS


Complexity: 
	O(log N) insertion and extraction; O(1) root access.