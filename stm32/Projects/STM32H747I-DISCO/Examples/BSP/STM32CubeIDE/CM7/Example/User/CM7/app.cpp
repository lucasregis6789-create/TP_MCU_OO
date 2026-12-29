#include "app.h"
#include "perf.h"

void App::logic(const platform::Input& in) {
    uint32_t t0 = platform::cycles();

    // gigue : écart entre deux ticks consécutifs et la période idéale
    if (haveTick_) {
        uint32_t expected = (uint32_t)cfg::TICK_MS * 1000u * platform::cyclesPerUs();
        uint32_t delta = t0 - lastTick_;
        perf::record(perf::JITTER, delta > expected ? delta - expected : expected - delta);
    }
    lastTick_ = t0;
    haveTick_ = true;

    // latence entrée -> jeu (seulement si l'état vient d'une interruption : version RTOS)
    if (in.stamp != 0 && in.stamp != lastStamp_) {
        lastStamp_ = in.stamp;
        perf::record(perf::LATENCY, t0 - in.stamp);
    }

    controller_.update(in);
    if (Game* g = controller_.game()) g->tick();

    perf::record(perf::LOGIC, platform::cycles() - t0);
}

void App::draw() {
    uint32_t t0 = platform::cycles();
    view_.render(controller_.game(), controller_.ui());
    perf::record(perf::DRAW, platform::cycles() - t0);

    uint32_t now = platform::millis();                 // statistiques affichées une fois par seconde
    if (now - lastStat_ >= 1000) {
        lastStat_ = now;
        char buf[48];
        perf::format(buf, sizeof buf);
        view_.setPerfText(buf);
    }
}

void App::step(const platform::Input& in) {
    logic(in);
    if (++frame_ >= cfg::RENDER_EVERY) {
        frame_ = 0;
        draw();
    }
}
