# Exercise 1386: Integrated acknowledged telemetry outbox

## Practical question and requirements
Single owner uses a four-message static queue; one in-flight head; retain on disconnect; new connection generation invalidates stale ACK; retransmission may duplicate delivery. RAM only, no full MQTT session protocol.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
