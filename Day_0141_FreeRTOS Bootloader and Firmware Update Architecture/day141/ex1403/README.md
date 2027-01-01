# Exercise 1403 — Boot candidate selection

## Practical question
Choose an authenticated compatible trial image only if trial budget is positive and version not below trusted floor; otherwise choose verified confirmed image or recovery.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
