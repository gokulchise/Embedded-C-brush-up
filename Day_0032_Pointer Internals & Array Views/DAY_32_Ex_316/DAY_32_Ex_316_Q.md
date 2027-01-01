Exercise 316 — Capstone: Bounded Interleaved Sample Processor

Objective: 
	Calculate individual channel averages from interleaved sensor samples without copying the input buffer.
	
Input
uint16_t data[] = {
    100, 1000,
    200, 2000,
    300, 3000
};

Illustration:

		Channel 0 			Channel 1 
		100					1000
		200					2000
		300					3000
		
		Average: 200		Average: 2000
		
Complete project structure:
ex316/
├── samples.h
├── samples.c
├── main.c
├── check.h
├── README.md
└── output.txt


Public interface:
typedef struct
{
    const uint16_t *data;
    size_t capacity;
    size_t frames;
    size_t channels;
} SampleView;

bool Sample_Average(
    SampleView v,
    size_t channel,
    uint16_t *out);


Core calculation:
uint64_t sum = 0;

for (size_t f = 0; f < v.frames; ++f)
{
    sum += v.data[f * v.channels + channel];
}


- The complete implementation validates the layout, accumulation bounds and channel index before processing. Results are rounded to the nearest integer, with ties rounded upward.

Actual output
	Channel 0=200; Channel 1=2000
	2048 exhaustive two-sample channel checks: PASS


Complexity: 
	O(N) time per channel and O(1) auxiliary space.