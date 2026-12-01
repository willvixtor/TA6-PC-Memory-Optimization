# Xbox / unified-memory porting notes

This document is an architectural checklist, not Xbox GDK code.

1. Build a platform-specific telemetry provider using the supported Xbox GDK/title APIs for the target console generation.
2. Use the title's platform-defined memory regions, budgets, reservations and development telemetry; do not reuse Windows DXGI queries.
3. Map platform memory categories into a platform-neutral telemetry contract while preserving distinctions required by the console.
4. Integrate with the title's existing allocator, streaming, residency and resource lifetime model.
5. Account for shared CPU/GPU physical memory, bandwidth contention, OS/title reservations and platform certification requirements.
6. Validate on authorized development hardware with title-specific tools and performance captures.
7. Keep the Windows DXGI/D3D12 backend and Xbox backend separate behind a common interface.

No console memory capacities, reserved amounts or performance improvements are assumed here. Those values depend on the exact platform generation and title documentation.
