// WanderBehavior.h : 徘徊
//   プレイヤーが近くにいないとき、周囲のランダムな地点へ歩き、ときどき立ち止まる
#pragma once
#include "IEnemyBehavior.h"

class WanderBehavior : public IEnemyBehavior {
public:
    void   OnEnter(const Enemy& e, const AIContext& ctx) override;
    VECTOR Direction(const Enemy& e, const AIContext& ctx, float dt) override;
    float  SpeedScale() const override { return 0.45f; }

private:
    void PickTarget(const Enemy& e, const AIContext& ctx);

    VECTOR target_ = VGet(0.0f, 0.0f, 0.0f);
    float  timeout_ = 0.0f;
    float  pause_ = 0.0f;
};