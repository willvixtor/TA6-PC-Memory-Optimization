# Windows / DirectX 12 implementation guide

1. Enumerate DXGI adapters and identify the adapter selected for rendering. Retain adapter LUID.
2. Create the D3D12 device and query architecture/capability structures per node.
3. Query local and non-local budgets using `IDXGIAdapter3::QueryVideoMemoryInfo`.
4. Register a budget-change notification event; when signaled, re-query both segments.
5. Feed telemetry into the portable `MemoryPolicy`.
6. Map returned actions to the engine cache, mip, upload and eviction systems.
7. For residency, enqueue make-resident work and wait on the signaled fence before executing GPU work that references those objects.
8. Track last-use fences for every queue that can reference an object. Evict/destroy only after all required fences complete.
9. Query optional GPU-upload-heap support. Keep standard upload/copy path as fallback.
10. Handle allocation failure, device removed/reset and adapter loss.
11. Log budget, usage, resident bytes, upload bytes, mip changes, evictions, copy times, frame-time percentiles and stutters.

## Important
The Windows samples are small integration examples, not a complete production resource manager. The title must own COM object lifetimes, event/thread lifecycle, queue synchronization, resource barriers, descriptor lifetime, upload ring buffers, and actual texture/asset streaming.
