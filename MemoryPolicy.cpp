#include "MemoryPolicy.h"
namespace memopt {
MemoryPolicy::MemoryPolicy(Thresholds t) : thresholds_(t) {}
Pressure MemoryPolicy::classify(const SegmentTelemetry& s, Pressure previous) const {
    if (s.budgetBytes == 0) return Pressure::Unknown;
    const double ratio = static_cast<double>(s.usageBytes) /
                         static_cast<double>(s.budgetBytes);
    if (ratio >= thresholds_.enterCritical || s.usageBytes > s.budgetBytes)
        return Pressure::Critical;
    if (ratio >= thresholds_.enterHigh) return Pressure::High;
    if (previous == Pressure::Critical && ratio >= thresholds_.exitCritical)
        return Pressure::Critical;
    if ((previous == Pressure::Critical || previous == Pressure::High) &&
        ratio >= thresholds_.exitHigh) return Pressure::High;
    if (ratio >= thresholds_.enterWatch) return Pressure::Watch;
    if ((previous == Pressure::Critical || previous == Pressure::High ||
         previous == Pressure::Watch) && ratio >= thresholds_.exitWatch)
        return Pressure::Watch;
    return Pressure::Normal;
}
Decision MemoryPolicy::evaluate(const Telemetry& t) {
    localState_ = classify(t.local, localState_);
    nonLocalState_ = classify(t.nonLocal, nonLocalState_);
    Decision d;
    d.localPressure = localState_;
    d.nonLocalPressure = nonLocalState_;
    const auto p = d.localPressure;
    d.stopSpeculativePrefetch = p == Pressure::High || p == Pressure::Critical;
    d.trimReloadableCaches = p == Pressure::Watch || p == Pressure::High ||
                             p == Pressure::Critical;
    d.requestLowerTextureMips = p == Pressure::High || p == Pressure::Critical;
    d.deferNonCriticalUploads = p == Pressure::High || p == Pressure::Critical;
    d.requestFenceSafeEviction = p == Pressure::Critical;
    return d;
}
}
