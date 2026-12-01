# Test plan

## Matrix
Use `SCENARIO_MATRIX.md` and include UMA, discrete, low-VRAM, eGPU, hybrid, multi-adapter, background pressure, alt-tab, device loss and long-soak cases.

## Workloads
- Cold launch and warmed cache.
- Repeated high-speed traversal.
- Rapid camera rotation and dense scene entry.
- Teleport/fast travel.
- Long-duration soak.
- Background GPU memory load.
- Focus/alt-tab transitions.
- Allocation failure and supported device-loss test.

## Metrics
Average FPS; 1% low; frame-time p50/p95/p99; stutter count; local/non-local budget and usage; reservations; resident bytes; allocations; make-resident/eviction events; upload bytes; copy duration; mip transitions; CPU/GPU frame time; device-removal events; visual quality.

## Method
Fix scene/path, camera, resolution, settings, driver, OS build, background processes and run duration. Repeat each run. Publish raw logs and hardware metadata. Compare against an unchanged baseline.

## Acceptance
Set pass/fail thresholds before testing. Reject changes that improve average FPS while materially worsening p99 frame time, visual correctness, crashes or memory safety. No gains are claimed by this repository.
