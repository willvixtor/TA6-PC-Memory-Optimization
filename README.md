# GTA6-PC-Memory-Optimization — Unified v3.0

**Engineering research proposal and engine-agnostic prototype**  
**Core:** C++20 · **Windows integration path:** DXGI + Direct3D 12

> This is not an official GTA VI patch, does not contain Rockstar code, and has not been tested in GTA VI. It is an independent proposal. Integrating it into a commercial game requires authorized access to that game's engine, source code, build system, asset pipeline and test environment.

## What this unified release contains

This v3 consolidates the original v1 architecture and code, the v2 hysteretic pressure/streaming policy and D3D12 examples, and adds a more complete integration and validation framework.

- Separate local and non-local memory telemetry; never pretend RAM and VRAM are one interchangeable high-speed pool.
- Dynamic budget pressure classification with hysteresis.
- Ordered mitigation plans: stop speculative prefetch, trim reloadable caches, reduce distant texture detail, defer optional uploads and request fence-safe eviction.
- Asset streaming/mip decision policy.
- Adapter profile model for UMA/iGPU, discrete GPU, low-VRAM, eGPU and multi-adapter.
- Windows DXGI budget query and budget-change notification sample.
- D3D12 residency and optional GPU-upload-heap capability examples.
- Engine-facing resource-lifetime contract and device-loss recovery guidance.
- Xbox/console unified-memory adaptation design notes (requires the relevant platform GDK and title code; Windows DXGI code is not an Xbox implementation).
- Automated portable C++20 tests, CI workflow, hardware matrix, benchmark template and integration checklist.

## Quick start — portable core

```bash
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build --build-config Release --output-on-failure
```

The portable core builds without Windows SDK or GPU hardware. Windows-only examples are conditionally built on Windows and need a current Windows SDK / DirectX 12 toolchain.

## Status: what is actually implemented

| Component | v3 status |
|---|---|
| Portable pressure policy + hysteresis | Implemented and unit-tested |
| Streaming/mip decision policy | Implemented and unit-tested |
| Adapter scenario/profile classification | Implemented as policy inputs |
| DXGI local/non-local budget query | Windows integration sample |
| DXGI budget-change event registration | Windows integration sample |
| D3D12 residency enqueue helper | Windows integration sample; renderer must provide fence/lifetime discipline |
| GPU upload heap feature query | Windows integration sample; optional path only |
| Xbox unified-memory integration | Architecture/specification plan only; requires Xbox GDK |
| Actual asset streaming, texture upload, eviction scheduler | Engine-specific integration required |
| eGPU and multi-adapter performance | Requires real hardware validation |
| GTA VI integration / performance gains | Not available / not claimed |

## Repository layout

- `src/MemoryPolicy.*` — portable memory pressure policy (v1 + v2 consolidated).
- `src/StreamingPolicy.*` — asset mip/streaming decision policy.
- `src/AdapterProfile.h` — UMA/dGPU/eGPU/multi-adapter scenario inputs.
- `src/DxgiBudgetMonitor.*` — Windows DXGI telemetry and notification sample.
- `src/D3D12Integration.*` — residency and GPU-upload-heap capability sample.
- `tests/PolicyTests.cpp` — deterministic tests.
- `docs/` — architecture, algorithms, implementation, scenarios, test plan, limitations.
- `examples/benchmark-results-template.csv` — repeatable measurement template.

## Important engineering rules

1. Query OS-reported budgets; physical VRAM capacity is not the process budget.
2. Query local and non-local segments separately. UMA and discrete adapters have different memory-pool behavior.
3. Treat budget notifications as prompts to re-query, not as a complete telemetry snapshot.
4. Never evict or destroy a resource while any submitted GPU work can still reference it.
5. Residency calls are asynchronous; wait on the appropriate fence before using resources.
6. GPU upload heaps are optional, feature-gated and workload-dependent. Benchmark them; do not assume they are universally faster.
7. UMA shares physical memory but not unlimited bandwidth. Account for CPU/GPU contention and system-memory pressure.
8. eGPU is a topology/bandwidth/latency condition; benchmark the actual enclosure, cable, link and platform.
9. Multi-adapter requires explicit device ownership, sharing/copy rules and synchronization.
10. No fixed allocation percentage is universally correct. Tune thresholds from telemetry and target workloads.

## Integration boundary

This project emits **decisions**, not commands that blindly manipulate an unknown engine. The title's resource manager must map decisions to its own asset IDs, streaming system, heaps, queues, fences, descriptors and fallback settings. Do not inject this into a game process or modify protected binaries.

## License and contribution

See `LICENSE` and `CONTRIBUTING.md`. Contributions should include exact hardware, driver, OS build, API, scene/workload, settings, raw telemetry and repeatable steps.
