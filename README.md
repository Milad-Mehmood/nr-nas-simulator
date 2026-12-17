# 5G NAS Registration and PDU Session Simulator

This is a small C++20 foundation for a deterministic 5G NAS simulator. It is
intended to grow into a UE/AMF procedure simulator covering registration,
authentication, NAS security mode and PDU session management.

## Current foundation

- deterministic virtual event scheduler;
- UE and AMF endpoint abstractions;
- NAS message envelope and procedure-independent transport;
- configurable delay, loss and duplication;
- trace-friendly message delivery;
- basic unit-style foundation tests and a runnable demo.

The current code does **not** claim to implement 5G registration,
authentication or PDU-session procedures yet.

## Planned milestones

1. NAS architecture and foundation
2. 5G Registration
3. Authentication
4. NAS security mode
5. PDU Session Establishment
6. PDU Session modification and release
7. Timers, faults and recovery
8. Integration and validation

The initial model is one UE, one AMF, one simplified session-management peer
and one deterministic simulated transport. Real cryptography, NGAP/RRC, PHY,
multiple UEs and real network sockets are outside the initial scope.

## Build

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/nr_nas_demo
```
