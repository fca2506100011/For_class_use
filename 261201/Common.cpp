// Common.cpp
#include "Common.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace Common {

    VECTOR Flat(VECTOR v) { v.y = 0.0f; return v; }

    float Dist(const VECTOR& a, const VECTOR& b) { return VSize(Flat(VSub(a, b))); }

    VECTOR SafeNorm(const VECTOR& v) {
        float len = VSize(v);
        if (len < 1e-5f) return VGet(0.0f, 0.0f, 0.0f);
        return VScale(v, 1.0f / len);
    }

    float WrapPi(float a) {
        while (a > kPi)  a -= 2.0f * kPi;
        while (a < -kPi) a += 2.0f * kPi;
        return a;
    }

    float TurnToward(float cur, float target, float maxStep) {
        float d = WrapPi(target - cur);
        if (std::fabs(d) <= maxStep) return target;
        return cur + (d > 0.0f ? maxStep : -maxStep);
    }

    float RandF(std::mt19937& rng, float a, float b) {
        return std::uniform_real_distribution<float>(a, b)(rng);
    }

    void ClampToArena(VECTOR& p, float margin) {
        float lim = kArenaHalf - margin;
        p.x = std::clamp(p.x, -lim, lim);
        p.z = std::clamp(p.z, -lim, lim);
        p.y = 0.0f;
    }

    void DrawCenteredString(int y, const char* s, unsigned int color) {
        int w = GetDrawStringWidth(s, static_cast<int>(std::strlen(s)));
        DrawString((kScreenW - w) / 2, y, s, color);
    }

}  // namespace Common