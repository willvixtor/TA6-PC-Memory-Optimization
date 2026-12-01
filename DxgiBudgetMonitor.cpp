#ifdef _WIN32
#include "DxgiBudgetMonitor.h"
namespace memopt {
bool QueryDxgiMemory(IDXGIAdapter3* adapter, UINT node, bool uma, Telemetry& out) {
    if (!adapter) return false;
    DXGI_QUERY_VIDEO_MEMORY_INFO local{}, nonLocal{};
    if (FAILED(adapter->QueryVideoMemoryInfo(node, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &local)))
        return false;
    if (FAILED(adapter->QueryVideoMemoryInfo(node, DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL, &nonLocal)))
        return false;
    out.local = {local.Budget, local.CurrentUsage};
    out.nonLocal = {nonLocal.Budget, nonLocal.CurrentUsage};
    out.uma = uma;
    return true;
}
HANDLE RegisterBudgetChangeEvent(IDXGIAdapter3* adapter, DWORD& cookie) {
    if (!adapter) return nullptr;
    HANDLE eventHandle = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!eventHandle) return nullptr;
    if (FAILED(adapter->RegisterVideoMemoryBudgetChangeNotificationEvent(eventHandle, &cookie))) {
        CloseHandle(eventHandle);
        return nullptr;
    }
    return eventHandle;
}
void UnregisterBudgetChangeEvent(IDXGIAdapter3* adapter, DWORD cookie) {
    if (adapter) adapter->UnregisterVideoMemoryBudgetChangeNotification(cookie);
}
}
#endif
