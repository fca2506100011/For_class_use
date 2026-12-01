// WanderBehavior.cpp
#include "WanderBehavior.h"
#include "Enemy.h"
#include <cmath>

using namespace Common;

void WanderBehavior::OnEnter(const Enemy& e, const AIContext& ctx) {
    PickTarget(e, ctx);
}

VECTOR WanderBehavior::Direction(const Enemy& e, const AIContext& ctx, float dt) {
    if (pause_ > 0.0f) {                       // ‹xŒe’†
        pause_ -= dt;
        return VGet(0.0f, 0.0f, 0.0f);
    }
    timeout_ -= dt;
    VECTOR to = Flat(VSub(target_, e.Pos()));
    if (VSize(to) < 0.8f || timeout_ <= 0.0f) {   // “ž’… ¨ ­‚µ‹x‚ñ‚ÅŽŸ‚Ì–Ú“I’n‚Ö
        pause_ = RandF(*ctx.rng, 0.0f, 1.5f);
        PickTarget(e, ctx);
        return VGet(0.0f, 0.0f, 0.0f);
    }
    return SafeNorm(to);
}

void WanderBehavior::PickTarget(const Enemy& e, const AIContext& ctx) {
    float ang = RandF(*ctx.rng, 0.0f, 2.0f * kPi);
    float len = RandF(*ctx.rng, 5.0f, 15.0f);
    target_ = VAdd(e.Pos(), VGet(std::sin(ang) * len, 0.0f, std::cos(ang) * len));
    ClampToArena(target_, 3.0f);
    timeout_ = 8.0f;
}