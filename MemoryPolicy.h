#pragma once
#include <cstdint>

namespace memopt {
enum class Pressure : std::uint8_t { Unknown, Normal, Watch, High, Critical };

struct SegmentTelemetry {
    std::uint64_t budgetBytes{};
    std::uint64_t usageBytes{};
};
struct Telemetry {
    SegmentTelemetry local;
    SegmentTelemetry nonLocal;
    bool uma{};
};
struct Thresholds {
    double enterWatch{0.80};
    double enterHigh{0.90};
    double enterCritical{0.97};
    double exitWatch{0.76};
    double exitHigh{0.86};
    double exitCritical{0.93};
};
struct Decision {
    Pressure localPressure{Pressure::Unknown};
    Pressure nonLocalPressure{Pressure::Unknown};
    bool stopSpeculativePrefetch{};
    bool trimReloadableCaches{};
    bool requestLowerTextureMips{};
    bool deferNonCriticalUploads{};
    bool requestFenceSafeEviction{};
};
class MemoryPolicy {
public:
    explicit MemoryPolicy(Thresholds thresholds = {});
    Decision evaluate(const Telemetry& telemetry);
private:
    Thresholds thresholds_;
    Pressure localState_{Pressure::Unknown};
    Pressure nonLocalState_{Pressure::Unknown};
    Pressure classify(const SegmentTelemetry&, Pressure previous) const;
};
}
