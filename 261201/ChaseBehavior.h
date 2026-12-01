// ChaseBehavior.h : 追跡
//   方向ベクトル = プレイヤー位置 - 自分の位置 を正規化して進む
#pragma once
#include "IEnemyBehavior.h"

class ChaseBehavior : public IEnemyBehavior {
public:
    VECTOR Direction(const Enemy& e, const AIContext& ctx, float dt) override;
    float  SpeedScale() const override { return 1.0f; }
};