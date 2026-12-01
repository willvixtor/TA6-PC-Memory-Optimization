# Algorithms and policies

## Budget model
For each memory segment, compute `usage / budget` only when budget is non-zero. The OS budget is dynamic and process-specific. Do not substitute physical capacity or sum unlike pools.

## Pressure and hysteresis
Escalate immediately when an entry threshold is crossed. During recovery, retain the previous pressure state until its lower exit threshold is crossed. This prevents rapid toggling of quality and cache state.

Defaults in code are experiment starting points, not universal recommendations. Calibrate using frame-time percentiles and visual quality on target hardware.

## Mitigation order
1. Stop speculative prefetch.
2. Trim reloadable, low-priority caches.
3. Request coarser mips for distant/low-importance assets.
4. Defer non-critical uploads.
5. Request eviction of eligible resources only after fence completion.
6. Apply engine-defined optional quality reductions if still needed.
7. Restore quality gradually after sustained recovery.

Never discard current-frame render targets, critical gameplay data or resources with outstanding GPU references.

## Streaming score
The sample policy combines importance, distance and reload cost. A production renderer should use projected screen-space error, visibility/occlusion, camera velocity, asset dependencies, I/O/decompression latency and measured transfer costs.

## GPU upload heaps
Check the relevant D3D12 feature support before creating them. They are not universally supported and have restrictions. Use them only where measured workload benefits outweigh bandwidth and memory-budget costs. Preserve a conventional upload-heap-to-default-heap fallback.

## Recovery
On device removal/reset: stop submitting to the invalid device, capture the removal reason, invalidate device-owned objects, recreate device/queues/heaps, then reload resources from durable CPU/disk sources. Keep recovery logic in the renderer.
