#pragma once
#include "MemoryPolicy.h"
#include <cstdint>
namespace memopt {
struct AssetDemand {
    float importance01{0.5f};
    float distance01{0.5f};
    float reloadCost01{0.5f};
    std::uint32_t highestMip{};
    std::uint32_t lowestMip{};
};
struct StreamingDecision {
    std::uint32_t targetMip{};
    bool allowPrefetch{};
};
StreamingDecision ChooseMip(const AssetDemand&, Pressure);
}
