# Contributing

1. Open an issue describing the hardware, operating system, driver, API and workload.
2. Separate measured facts from hypotheses.
3. Include a reproducible test case and raw CSV logs.
4. Keep platform-specific code behind compile-time guards and a portable interface.
5. Never add code that bypasses DRM, anti-cheat, access controls or proprietary game protections.
6. Do not claim GTA VI compatibility without authorized engine integration and reproducible validation.
7. Run `cmake`, build and `ctest` before submitting.

## Required benchmark metadata

GPU/adapter model, vendor/device ID, driver, OS build, CPU, RAM, VRAM, UMA/dGPU/eGPU topology, API, resolution, graphics settings, scene/path, run duration, background applications and temperature/power state.
