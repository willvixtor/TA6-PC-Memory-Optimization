#ifdef _WIN32
#include "D3D12Integration.h"
namespace memopt {
HRESULT EnqueueResidency(ID3D12Device3* device,
                         const std::vector<ID3D12Pageable*>& objects,
                         ID3D12Fence* fence, UINT64 value) {
    if (!device || !fence || objects.empty()) return E_INVALIDARG;
    return device->EnqueueMakeResident(D3D12_RESIDENCY_FLAG_NONE,
        static_cast<UINT>(objects.size()), objects.data(), fence, value);
}
bool SupportsGpuUploadHeap(ID3D12Device* device) {
    if (!device) return false;
    D3D12_FEATURE_DATA_D3D12_OPTIONS16 options{};
    if (FAILED(device->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS16,
                                           &options, sizeof(options)))
        return false;
    return options.GPUUploadHeapSupported != FALSE;
}
}
#endif
