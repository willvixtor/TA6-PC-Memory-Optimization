# Known limitations / non-goals

- No GTA VI engine/source/assets/build environment or internal telemetry is included.
- No executable GTA VI patch is produced.
- Portable code implements policy decisions, not a full allocator or streaming engine.
- DXGI/D3D12 samples require Windows SDK compilation and real hardware validation.
- The residency helper does not track every queue/fence or own resource lifetimes.
- Actual tiled-resource/mip upload, decompression, descriptor updates and asset scheduling are engine-specific.
- Xbox integration requires Xbox GDK and authorized title code; Windows DXGI samples do not run as-is on Xbox.
- eGPU/multi-adapter performance cannot be established without hardware testing.
- GPU upload heaps are feature-gated, restricted and not guaranteed to improve performance.
- Thresholds are tunable experimental defaults.
