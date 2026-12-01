# Satellite Ground Control Simulator

Phase 1 starter: a toy virtual CPU with four registers, 256 dynamically allocated integer memory cells, a program counter and four instructions.

## Run

Requires a C++17 compiler. On macOS, install Xcode command-line tools if needed (`xcode-select --install`).

```sh
c++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o satellite
./satellite
```

Expected output: `Battery: 75%`.

## Roadmap

1. Extend the CPU with SUB, CMP, conditional jumps, instruction limits, checked arithmetic and tests.
2. Parse a textual assembly language; model sensors and generate telemetry.
3. Build a bounded thread-safe circular buffer and priority command queue; use worker threads and condition variables.
4. Separate satellite and ground station processes; implement framed TCP packets, validation and reconnect handling.
5. Add a ground control dashboard and fault injection scenarios.