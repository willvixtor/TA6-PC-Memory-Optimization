#include "StreamingPolicy.h"
#include <algorithm>
namespace memopt {
StreamingDecision ChooseMip(const AssetDemand& a, Pressure p) {
    const auto lo = std::min(a.highestMip, a.lowestMip);
    const auto hi = std::max(a.highestMip, a.lowestMip);
    const float importance = std::clamp(a.importance01, 0.0f, 1.0f);
    const float distance = std::clamp(a.distance01, 0.0f, 1.0f);
    const float reload = std::clamp(a.reloadCost01, 0.0f, 1.0f);
    float detail = 0.65f * importance + 0.20f * (1.0f - distance) + 0.15f * reload;
    if (p == Pressure::Watch) detail -= 0.10f;
    if (p == Pressure::High) detail -= 0.25f;
    if (p == Pressure::Critical) detail -= 0.45f;
    detail = std::clamp(detail, 0.0f, 1.0f);
    const auto mip = static_cast<std::uint32_t>(
        hi - static_cast<std::uint32_t>(detail * static_cast<float>(hi - lo)));
    return {std::clamp(mip, lo, hi), p == Pressure::Normal && importance > 0.35f};
}
}
