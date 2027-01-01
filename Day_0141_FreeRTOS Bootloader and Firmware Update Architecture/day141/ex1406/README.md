# Exercise 1406 — A/B firmware trial and rollback supervisor

## Practical question
Model durable metadata with confirmed version, trial version, remaining attempts and in-progress boot token. Only verified candidates enter trial; reserve attempt before launch, confirm only matching trial token, roll back after two failed boots. Persistence is an atomic model, not real flash.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
