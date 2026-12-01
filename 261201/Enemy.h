// Enemy.h : 敵。状態(State)を管理し、実際の移動方向は行動クラス(IEnemyBehavior)に任せる
#pragma once
#include "GameObject.h"
#include "IEnemyBehavior.h"
#include <array>
#include <memory>

class Enemy : public GameObject {
public:
    enum class State { Wander = 0, Flank = 1, Chase = 2 };

    static constexpr float kDetectRange = 16.0f;  // この距離以内でプレイヤーに気づく
    static constexpr float kLoseRange = 26.0f;  // この距離以上離れると見失う
    static constexpr float kAttackRange = 1.8f;
    static constexpr float kFlankRadius = 6.0f;   // 回り込み時にプレイヤーとの間を保つ距離
    static constexpr float kWindupTime = 0.35f;  // 攻撃の予備動作
    static constexpr float kAttackCooldown = 1.2f;
    static constexpr float kBaseSpeed = 4.5f;

    // flankAngle : プレイヤーの正面を0としたときの回り込み先の角度(rad)
    //              ±π/2=真横, π=真後ろ, 0=回り込まず直進
    Enemy(const VECTOR& pos, float flankAngle, float speedMul);

    void Update(float dt, const AIContext& ctx);
    void Draw() const override;

    void  Kill() { alive_ = false; }
    bool  ConsumeHit();                          // 攻撃が発生したフレームだけ true
    float FlankAngle() const { return flankAngle_; }
    float AttackRange() const { return kAttackRange; }
    State GetState() const { return state_; }

private:
    void ChangeState(State next, const AIContext& ctx);
    IEnemyBehavior& Current();

    State state_ = State::Wander;
    std::array<std::unique_ptr<IEnemyBehavior>, 3> behaviors_;

    float flankAngle_;
    float speed_;
    float windup_ = 0.0f;
    float cooldown_ = 0.0f;
    bool  pendingHit_ = false;
    bool  started_ = false;
};