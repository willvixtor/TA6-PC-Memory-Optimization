# Complete scenario matrix

| Scenario | Risk | Policy response | Required validation |
|---|---|---|---|
| Xbox/console UMA | Shared pool contention | Platform telemetry provider; tune working set | Xbox GDK title build and devkit |
| Windows UMA/iGPU | Shared bandwidth/system RAM | Avoid needless copies; track budget | Multiple integrated GPU generations |
| Low-VRAM dGPU | Residency pressure | Mips/cache/prefetch/defer | 4–8 GB class and background load |
| Mid/high-VRAM dGPU | Dynamic process budget | Budget-driven working set | AMD and NVIDIA representative devices |
| eGPU | Link latency/bandwidth | Batch transfers; adapter fallback | Thunderbolt/USB4 topology, link negotiated |
| Hybrid iGPU+dGPU | Wrong adapter/resource ownership | Explicit LUID and device ownership | Laptop hybrid configurations |
| Multi-adapter | Cross-device synchronization | Explicit copy/share path or disable | Only supported hardware/API paths |
| Background GPU load | Budget suddenly shrinks | Re-query on event and degrade safely | Browser/video/other 3D app active |
| Alt-tab / foreground loss | Budget can change sharply | Fast safe trim and later gradual restore | Repeated focus transitions |
| Allocation failure | Out-of-memory | Fallback quality and reload path | Fault injection |
| Device removed/reset | Invalid GPU objects | Controlled device recreation | Supported debug/fault setup |
| Fast travel / traversal | Streaming burst | Prioritize visible/near assets | Repeatable camera/route capture |
| Long soak | Fragmentation/leaks/cache creep | Telemetry and bounded cache policy | Multi-hour run |
| Thermal/power throttling | Frame-time instability | Do not misdiagnose as memory issue | Log clocks, power and temperature |

Xbox rows describe a porting architecture, not Windows API compatibility. Multi-adapter and eGPU claims require physical test data.
