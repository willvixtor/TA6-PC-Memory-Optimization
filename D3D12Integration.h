#pragma once
#ifdef _WIN32
#include <d3d12.h>
#include <vector>
namespace memopt {
HRESULT EnqueueResidency(ID3D12Device3* device,
                         const std::vector<ID3D12Pageable*>& objects,
                         ID3D12Fence* residencyFence, UINT64 fenceValue);
bool SupportsGpuUploadHeap(ID3D12Device* device);
}
#endif
