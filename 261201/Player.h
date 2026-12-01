// Player.h : ƒvƒŒƒCƒ„[ (ˆÚ“® / UŒ‚ / HP)
#pragma once
#include "GameObject.h"
#include "Input.h"

class Player : public GameObject {
public:
    static constexpr float kMaxHp = 100.0f;
    static constexpr float kSpeed = 8.0f;
    static constexpr float kAttackDuration = 0.20f;
    static constexpr float kAttackCooldown = 0.45f;
    static constexpr float kReach = 3.2f;   // UŒ‚‚Ì“Í‚­‹——£
    static constexpr float kHalfAngle = 1.2f;   // UŒ‚”ÍˆÍ(îŒ`)‚Ì”¼Šp rad
    static constexpr float kInvincible = 0.8f;   // ”í’eŒã‚Ì–³“GŽžŠÔ

    Player();

    void Update(float dt, const Input& in);
    void Draw() const override;
    void TakeDamage(float dmg);

    bool  IsAttacking() const { return attackTime_ > 0.0f; }
    bool  IsDead() const { return hp_ <= 0.0f; }
    float Hp() const { return hp_; }
    float HitFlashRatio() const { return invincibleTime_ / kInvincible; }

    // îŒ`‚ÌUŒ‚”ÍˆÍ‚É‘ÎÛ‚ª“ü‚Á‚Ä‚¢‚é‚©
    bool CanHit(const VECTOR& target, float targetRadius) const;

private:
    float hp_ = kMaxHp;
    float attackTime_ = 0.0f;
    float attackCd_ = 0.0f;
    float invincibleTime_ = 0.0f;
};