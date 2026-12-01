// FlankBehavior.cpp
#include "FlankBehavior.h"
#include "Enemy.h"
#include <algorithm>
#include <cmath>

using namespace Common;

void FlankBehavior::Angles(const Enemy& e, const AIContext& ctx, float& thetaE, float& thetaT, float& d) {
    VECTOR rel = Flat(VSub(e.Pos(), ctx.playerPos));
    d = VSize(rel);
    thetaE = (d > 1e-4f) ? std::atan2(rel.x, rel.z) : 0.0f;
    float playerYaw = std::atan2(ctx.playerForward.x, ctx.playerForward.z);
    thetaT = playerYaw + e.FlankAngle();
}

VECTOR FlankBehavior::Direction(const Enemy& e, const AIContext& ctx, float) {
    float thetaE, thetaT, d;
    Angles(e, ctx, thetaE, thetaT, d);
    float diff = WrapPi(thetaT - thetaE);                  // 目標角度までの差

    VECTOR radialIn = VGet(-std::sin(thetaE), 0.0f, -std::cos(thetaE));  // プレイヤー方向
    VECTOR tangent = VGet(std::cos(thetaE), 0.0f, -std::sin(thetaE));   // 周回方向
    if (diff < 0.0f) tangent = VScale(tangent, -1.0f);

    float r = Enemy::kFlankRadius;
    float radialW = std::clamp((d - r) / r, -1.0f, 1.0f);        // 遠ければ接近、近ければ離れる
    float tangW = 0.4f + 0.6f * (std::fabs(diff) / kPi);       // 角度差が大きいほど強く回り込む
    return SafeNorm(VAdd(VScale(radialIn, radialW), VScale(tangent, tangW)));
}

bool FlankBehavior::IsFinished(const Enemy& e, const AIContext& ctx) const {
    float thetaE, thetaT, d;
    Angles(e, ctx, thetaE, thetaT, d);
    return std::fabs(WrapPi(thetaT - thetaE)) < 0.4f && d < Enemy::kFlankRadius * 1.6f;
}