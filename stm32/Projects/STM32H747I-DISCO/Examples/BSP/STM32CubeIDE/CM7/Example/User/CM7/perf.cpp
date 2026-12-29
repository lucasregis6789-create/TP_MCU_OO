#include "perf.h"
#include "platform.h"
#include <stdio.h>

namespace {
    volatile uint32_t maxCycles[perf::N_METRICS];
    volatile uint32_t totalCycles[perf::N_METRICS];
    volatile uint32_t idleCount = 0;

    uint32_t calIdle0 = 0, calMs0 = 0;
    uint32_t idlePerMs = 0;                 // tours d'attente par ms quand le CPU est entièrement libre
    uint32_t statIdle0 = 0, statMs0 = 0;
}

namespace perf {

void record(Metric m, uint32_t c) {
    if (c > maxCycles[m])   maxCycles[m] = c;
    if (c > totalCycles[m]) totalCycles[m] = c;
}

unsigned totalMaxUs(Metric m) {
    uint32_t k = platform::cyclesPerUs();
    return k ? totalCycles[m] / k : 0;
}

void idle() { idleCount = idleCount + 1; }

void calibrateStart() { calIdle0 = idleCount; calMs0 = platform::millis(); }

void calibrateEnd() {
    uint32_t ms = platform::millis() - calMs0;
    if (ms == 0) ms = 1;
    idlePerMs = (idleCount - calIdle0) / ms;
    if (idlePerMs == 0) idlePerMs = 1;
    statIdle0 = idleCount;
    statMs0 = platform::millis();
}

void format(char* buf, int n) {
    uint32_t now = platform::millis();
    uint32_t ms = now - statMs0;
    if (ms == 0) ms = 1;
    uint32_t di = idleCount - statIdle0;
    statIdle0 = idleCount;
    statMs0 = now;

    int cpu = -1;                              // -1 : référence non mesurée (affiché "--")
    if (idlePerMs != 0) {
        int idlePct = (int)((uint64_t)di * 100 / ((uint64_t)idlePerMs * ms));
        if (idlePct > 100) idlePct = 100;
        cpu = 100 - idlePct;
    }

    uint32_t k = platform::cyclesPerUs();
    if (k == 0) k = 1;
    unsigned us[N_METRICS];
    for (int i = 0; i < N_METRICS; ++i) { us[i] = maxCycles[i] / k; maxCycles[i] = 0; }

    char cpuTxt[16];
    if (cpu < 0) snprintf(cpuTxt, sizeof cpuTxt, "--");
    else         snprintf(cpuTxt, sizeof cpuTxt, "%d%%", cpu);

    if (us[LATENCY] == 0) snprintf(buf, n, "CPU %s J %u L %u D %u I --", cpuTxt, us[JITTER], us[LOGIC], us[DRAW]);
    else                  snprintf(buf, n, "CPU %s J %u L %u D %u I %u", cpuTxt, us[JITTER], us[LOGIC], us[DRAW], us[LATENCY]);
}

}  // namespace perf
