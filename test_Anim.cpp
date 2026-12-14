// Tests for the animation maths in Anim.h. No SFML needed.
#include <cmath>
#include <iostream>
#include "Anim.h"

static int failures = 0;

static void check(bool ok, const char* what) {
    if (!ok) {
        std::cerr << "FAILED: " << what << std::endl;
        failures++;
    }
}

static bool near(float a, float b) { return std::fabs(a - b) < 0.001f; }

int main() {
    check(near(anim::easeOutCubic(0.f), 0.f) && near(anim::easeOutCubic(1.f), 1.f), "ease ends");
    check(anim::easeOutCubic(0.5f) > 0.5f, "ease is fast at the start");
    check(near(anim::easeOutCubic(2.f), 1.f) && near(anim::easeOutCubic(-1.f), 0.f), "ease clamps");

    check(near(anim::pulse(0.f), 0.f) && near(anim::pulse(1.f), 0.f) && near(anim::pulse(0.5f), 1.f), "pulse shape");

    check(near(anim::bob(0.f, 4.f, 2.f), 0.f), "bob starts at zero");
    check(near(anim::bob(0.5f, 4.f, 2.f), 4.f), "bob peaks a quarter period in");

    check(near(anim::approach(10.f, 4.f, 2.f, 1.f), 8.f), "approach moves down by rate*dt");
    check(near(anim::approach(10.f, 9.5f, 2.f, 1.f), 9.5f), "approach does not overshoot down");
    check(near(anim::approach(3.f, 5.f, 1.f, 0.5f), 3.5f), "approach moves up");
    check(near(anim::approach(3.f, 3.2f, 10.f, 1.f), 3.2f), "approach does not overshoot up");

    anim::Rgb full = anim::hpColor(1.f), mid = anim::hpColor(0.5f), low = anim::hpColor(0.f);
    check(full.g > full.r, "full health is green");
    check(mid.r > 200 && mid.g > 150, "half health is yellow");
    check(low.r > low.g + 100, "empty health is red");
    check(anim::hpColor(5.f).g == full.g, "hpColor clamps");

    anim::Point start = anim::arcPoint(0.f, 10.f, 20.f, 110.f, 220.f, 50.f);
    anim::Point mid2 = anim::arcPoint(0.5f, 10.f, 20.f, 110.f, 220.f, 50.f);
    anim::Point end = anim::arcPoint(1.f, 10.f, 20.f, 110.f, 220.f, 50.f);
    check(near(start.x, 10.f) && near(start.y, 20.f), "arc starts at the start");
    check(near(end.x, 110.f) && near(end.y, 220.f), "arc ends at the end");
    check(near(mid2.x, 60.f) && near(mid2.y, 120.f - 50.f), "arc lifts the middle");

    if (failures == 0) std::cout << "Animation tests passed." << std::endl;
    return failures == 0 ? 0 : 1;
}
