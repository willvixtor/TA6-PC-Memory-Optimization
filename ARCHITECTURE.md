# Architecture

## Pipeline

`Adapter discovery -> OS/API telemetry -> pressure policy -> engine action request -> resource manager -> fence-safe residency/streaming -> telemetry`

The portable layer is deterministic and has no DirectX dependency. The platform layer reads adapter budgets and capabilities. The engine adapter is responsible for translating generic decisions into real engine resource operations.

## Hardware scenarios

### UMA / integrated GPU
Treat system memory as shared physical capacity, not free GPU memory. Monitor the OS-provided budget, total system-memory pressure and CPU/GPU bandwidth contention. Avoid unnecessary CPU-to-GPU copies where architecture and resource usage make direct access beneficial.

### Discrete GPU
Keep frequently sampled working-set resources in local memory where practical. Track local and non-local budgets independently. Do not rely on the OS moving over-budget resources as a normal strategy.

### Low-VRAM
Reduce speculative prefetch, trim reloadable caches, select coarser mips for distant/low-importance assets, defer optional uploads and evict only resources whose last-use fences have completed.

### eGPU
Treat it as an adapter with external-link constraints. Measure transfer latency/bandwidth, avoid round trips, batch uploads and provide fallback to the internal adapter. Do not assume a single Boolean can characterize all eGPU configurations.

### Hybrid graphics
Enumerate adapters, record LUIDs and choose the rendering adapter deliberately. Avoid accidentally creating resources on one adapter and consuming them on another without an explicit supported sharing/copy path.

### Multi-adapter
Maintain a per-device/per-node budget and resource ownership model. Cross-adapter sharing has heap/resource restrictions and requires explicit synchronization. Benchmark whether parallelism outweighs transfer and synchronization costs.

### Xbox / console unified memory
The design concept is to expose a platform-specific telemetry provider and resource-policy adapter. The Xbox implementation must use the appropriate Xbox GDK/title APIs, platform memory regions/budgets and certification rules. Windows DXGI calls in this repository are not portable to Xbox and must not be presented as an Xbox patch. The title's existing memory allocator, residency and streaming architecture must be integrated by its authorized developers.

## Resource metadata contract

Each resource exposed to the engine adapter should provide: stable ID, bytes per mip/quality tier, importance, screen-space error, distance/visibility, last-used frame, predicted next use, reload/decompression cost, owner adapter/node, last-use fence values, reloadability and minimum quality.

## Safety invariants

- No use-after-free of GPU resources.
- No eviction before all relevant queues have passed last-use fences.
- No wait on a fence value that cannot be signaled.
- Descriptors and backing resources outlive all command-list references.
- Feature support is queried before optional heap types are created.
- Allocation/residency failure has a deterministic fallback.
- Device removal invalidates device-owned objects and triggers controlled recreation.
