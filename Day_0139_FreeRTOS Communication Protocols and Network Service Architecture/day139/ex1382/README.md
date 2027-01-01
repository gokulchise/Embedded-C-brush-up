# Exercise 1382: MQTT-style acknowledgment correlation

## Practical question and requirements
Model one in-flight message with nonzero packet ID and connection generation; reject mismatched acknowledgment. Not a full MQTT implementation.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
