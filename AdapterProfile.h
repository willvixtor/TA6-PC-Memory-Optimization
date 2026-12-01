#pragma once
#include <cstdint>
namespace memopt {
enum class AdapterKind : std::uint8_t {
    Unknown, IntegratedUMA, DiscreteGPU, ExternalGPU, MultiAdapterNode, ConsoleUMA
};
struct AdapterProfile {
    AdapterKind kind{AdapterKind::Unknown};
    bool sharedPhysicalMemory{};
    bool externalLink{};
    bool multiNode{};
    std::uint64_t adapterLuidLow{};
    std::uint64_t adapterLuidHigh{};
};
// Classification is supplied by the platform layer; do not guess eGPU from name alone.
}
