// FlankBehavior.h : 回り込み
//   プレイヤーの周囲を円弧状に回り、「プレイヤーの向き + flankAngle」の位置を目指す
#pragma once
#include "IEnemyBehavior.h"

class FlankBehavior : public IEnemyBehavior {
public:
    VECTOR Direction(const Enemy& e, const AIContext& ctx, float dt) override;
    bool   IsFinished(const Enemy& e, const AIContext& ctx) const override;
    float  SpeedScale() const override { return 1.25f; }

private:
    // thetaE: プレイヤーから見た敵の角度 / thetaT: 目標角度 / d: プレイヤーとの距離
    static void Angles(const Enemy& e, const AIContext& ctx, float& thetaE, float& thetaT, float& d);
};