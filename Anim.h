#ifndef ANIM_H
#define ANIM_H

// Small animation maths with no SFML, so the tests can include it.

#include <cmath>

namespace anim {

const float PI = 3.14159265f;

inline float clamp01(float t) { return t < 0.f ? 0.f : (t > 1.f ? 1.f : t); }

inline float lerp(float a, float b, float t) { return a + (b - a) * t; }

// Starts fast, ends slow. t is clamped to 0..1.
inline float easeOutCubic(float t) {
    t = clamp01(t);
    float u = 1.f - t;
    return 1.f - u * u * u;
}

// 0 at both ends, 1 in the middle: good for a lunge that goes out and comes back.
inline float pulse(float t) { return std::sin(clamp01(t) * PI); }

// Up and down movement for a standing creature.
inline float bob(float seconds, float amplitude, float period) {
    return std::sin(seconds / period * 2.f * PI) * amplitude;
}

// Move `shown` toward `target` by at most `rate` units per second.
inline float approach(float shown, float target, float rate, float dt) {
    float step = rate * dt;
    if (shown < target) return shown + step > target ? target : shown + step;
    return shown - step < target ? target : shown - step;
}

struct Rgb { int r, g, b; };

// Green when healthy, yellow in the middle, red when low. fraction is 0..1.
inline Rgb hpColor(float fraction) {
    float f = clamp01(fraction);
    if (f > 0.5f) {
        float t = (f - 0.5f) * 2.f;  // 1 at full health
        return {(int)lerp(235, 80, t), (int)lerp(200, 205, t), (int)lerp(60, 90, t)};
    }
    float t = f * 2.f;  // 0 at empty
    return {(int)lerp(225, 235, t), (int)lerp(60, 200, t), (int)lerp(60, 60, t)};
}

// Point on a curved path from (x0, y0) to (x1, y1). `arc` lifts the middle
// of the path upward by that many pixels.
struct Point { float x, y; };
inline Point arcPoint(float t, float x0, float y0, float x1, float y1, float arc) {
    t = clamp01(t);
    return {lerp(x0, x1, t), lerp(y0, y1, t) - arc * pulse(t)};
}

}  // namespace anim

#endif
