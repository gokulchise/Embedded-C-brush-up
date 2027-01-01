Exercise 346 — Capstone: Bounded Contiguous-Block Byte Allocator

Objective: 
	Develop a complete reusable allocator supporting fixed-capacity byte storage, contiguous block allocation, metadata validation and safe release.
	
1. Memory configuration
-Parameter							Value
Total payload storage				128 bytes
Number of blocks					16
Block size							8 bytes
Allocation strategy					First fit
Dynamic memory allocation			None
Metadata validation					Enabled

Illustration:

	- Requested memory => 17 B 
	
	0		1		2		3		4		5		6		7		8		9		10		11		12		13		14		15
	USED 	USED 	USED 	FREE 	FREE	FREE	FREE	FREE	FREE	FREE	FREE	FREE	FREE	FREE	FREE	FREE
	
	- Allocated block 			=> 3 / 16 
	- Reserved memory 			=> 24 B 
	- Internal fragmentation 	=> 7 B 
	- Remaining free memory 	=> 104 B 
	
-> Illustration of a single allocation in an initially empty allocator.	

2. Complete project structure
ex346/
├── allocator.h
├── allocator.c
├── main.c
├── README.md
└── output.txt


3. Public data structures
#define BLOCKS     16U
#define BLOCK_SIZE 8U

typedef struct
{
    uint8_t data[BLOCKS * BLOCK_SIZE];
    uint8_t tags[BLOCKS];
    size_t sizes[BLOCKS];

} Allocator;

typedef struct
{
    size_t offset;
    size_t size;

} Handle;


4. Public APIs
bool Alloc_Valid(const Allocator *a);

bool Alloc_Reserve(
    Allocator *a,
    size_t bytes,
    Handle *out);

bool Alloc_Release(
    Allocator *a,
    Handle h);

uint8_t *Alloc_Data(
    Allocator *a,
    Handle h);


5. Core allocation calculation
size_t n = (bytes - 1U) / BLOCK_SIZE + 1U;


For a request of 17 bytes:
Required blocks  = 3
Reserved memory  = 24 bytes
Unused space     = 7 bytes


The allocator searches for a sufficiently large contiguous region and updates its metadata only when the allocation succeeds.

6. Actual verification results
-Test								Result
Fill all 16 blocks					PASSED
Allocation when full				Rejected
Fragmented free memory				Correctly handled
Allocation of 17 bytes				PASSED
Invalid block offset				Rejected
Incorrect handle size				Rejected
Double release before reuse			Rejected
Reuse released storage				PASSED
Allocation of all 128 bytes			PASSED
Corrupted metadata					Rejected

Actual program output:
	128-byte arena: full, fragmentation, reuse,
	invalid handles and metadata corruption: PASS


Implementation limitations: 
	This is a byte-storage allocator, not a general-purpose allocator for arbitrary typed objects. 
	The metadata consumes additional RAM. Handles must not be reused after release, because an old handle could match a subsequently allocated region. 
	The allocator is single-threaded.