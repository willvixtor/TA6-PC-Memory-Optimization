#include "MemoryPolicy.h"
#include "StreamingPolicy.h"
#include <cstdlib>
#include <iostream>
using namespace memopt;
#define CHECK(condition) do { if (!(condition)) { \
    std::cerr << "CHECK failed at line " << __LINE__ << ": " #condition << "\\n"; \
    return EXIT_FAILURE; \
} } while (false)
int main() {
    MemoryPolicy p;
    Telemetry t{{1000, 700}, {2000, 100}, false};
    auto a = p.evaluate(t);
    CHECK(a.localPressure == Pressure::Normal);
    t.local.usageBytes = 820;
    auto b = p.evaluate(t);
    CHECK(b.localPressure == Pressure::Watch && b.trimReloadableCaches);
    t.local.usageBytes = 920;
    auto c = p.evaluate(t);
    CHECK(c.localPressure == Pressure::High && c.stopSpeculativePrefetch);
    CHECK(c.requestLowerTextureMips && c.deferNonCriticalUploads);
    t.local.usageBytes = 880; // remain High until below exitHigh
    auto d = p.evaluate(t);
    CHECK(d.localPressure == Pressure::High);
    t.local.usageBytes = 800;
    auto e = p.evaluate(t);
    CHECK(e.localPressure == Pressure::Watch);
    t.local.usageBytes = 990;
    auto f = p.evaluate(t);
    CHECK(f.localPressure == Pressure::Critical && f.requestFenceSafeEviction);
    t.local.usageBytes = 700;
    auto g = p.evaluate(t);
    CHECK(g.localPressure == Pressure::Normal);

    Telemetry over{{100, 120}, {0, 0}, true};
    MemoryPolicy p2;
    auto h = p2.evaluate(over);
    CHECK(h.localPressure == Pressure::Critical);
    CHECK(h.nonLocalPressure == Pressure::Unknown);

    AssetDemand nearCritical{1.0f, 0.0f, 1.0f, 0, 5};
    auto normalMip = ChooseMip(nearCritical, Pressure::Normal);
    auto criticalMip = ChooseMip(nearCritical, Pressure::Critical);
    CHECK(normalMip.targetMip <= criticalMip.targetMip);
    CHECK(normalMip.allowPrefetch && !criticalMip.allowPrefetch);

    AssetDemand farUnimportant{0.1f, 0.95f, 0.1f, 0, 7};
    auto farMip = ChooseMip(farUnimportant, Pressure::High);
    CHECK(farMip.targetMip >= normalMip.targetMip);
    return 0;
}
