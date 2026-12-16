#pragma once
#include <cmath>

struct HorrorMode {
    bool active = false;
    float time = 0;
    bool keyHeld = false;

    bool update(bool down, float deltaTime)
    {
        bool toggled = down && !keyHeld;
        if (toggled) {
            active = !active;
            time = 0;
        }
        keyHeld = down;
        if (active) time += deltaTime;
        return toggled;
    }

    float studentStrike(int seat) const
    {
        if (!active) return 0;
        float strikesPerSecond = 1.25f + 0.05f * seat;
        float startOffset = 0.31f * seat;
        float phase = std::fmod(time * strikesPerSecond + startOffset, 1.0f);
        if (phase < 0.60f) return -0.45f * phase / 0.60f;
        if (phase < 0.72f) return -0.45f + 1.45f * (phase - 0.60f) / 0.12f;
        return (1.0f - phase) / 0.28f;
    }
};
