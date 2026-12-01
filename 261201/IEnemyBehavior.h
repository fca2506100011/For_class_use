// IEnemyBehavior.h : 敵の行動インターフェース (Strategy パターン)
#pragma once
#include "Common.h"
#include <random>

class Enemy;

// AIが毎フレーム参照する外部情報
struct AIContext {
    VECTOR        playerPos;
    VECTOR        playerForward;
    std::mt19937* rng;
};

class IEnemyBehavior {
public:
    virtual ~IEnemyBehavior() = default;

    // 状態に入った瞬間に呼ばれる
    virtual void OnEnter(const Enemy&, const AIContext&) {}

    // 進みたい方向 (正規化済み。止まるときはゼロベクトル)
    virtual VECTOR Direction(const Enemy&, const AIContext&, float dt) = 0;

    // 行動が完了したか (回り込み完了など)
    virtual bool IsFinished(const Enemy&, const AIContext&) const { return false; }

    // 基本速度に掛ける倍率
    virtual float SpeedScale() const = 0;
};