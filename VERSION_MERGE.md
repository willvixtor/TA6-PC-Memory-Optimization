# Version merge manifest

This repository is the unified continuation of the user's v1 and v2 project folders.

## Carried forward from v1
- Engine-agnostic open-world PC memory-management proposal.
- C++20 portable pressure policy.
- Separate DXGI local/non-local memory budget queries.
- UMA, discrete GPU, eGPU and multi-adapter architecture constraints.
- Original test intent and DirectX 12 integration boundary.

## Carried forward from v2
- Hysteretic pressure transitions.
- Streaming/mip decision policy.
- DXGI/D3D12 sample integration.
- Explicit status matrix and hardware test plan.

## Added in v3
- Unified source tree and common telemetry types.
- Adapter scenario model including hybrid graphics and console UMA porting boundary.
- Budget-change event registration sample.
- GPU-upload-heap feature-query sample.
- Engine adapter contract, Xbox porting notes and scenario matrix.
- CI workflow, contribution guide, MIT license and benchmark CSV template.
- Tests that remain active in Release builds.

The v3 source is a consolidation and refinement, not a binary patch. Platform-specific code remains a sample until compiled with the target SDK and validated on target hardware.
