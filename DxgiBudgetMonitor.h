#pragma once
#ifdef _WIN32
#include <windows.h>
#include <dxgi1_4.h>
#include "MemoryPolicy.h"
namespace memopt {
bool QueryDxgiMemory(IDXGIAdapter3* adapter, UINT node, bool uma, Telemetry& out);
HANDLE RegisterBudgetChangeEvent(IDXGIAdapter3* adapter, DWORD& cookie);
void UnregisterBudgetChangeEvent(IDXGIAdapter3* adapter, DWORD cookie);
}
#endif
