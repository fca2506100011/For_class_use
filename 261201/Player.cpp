// Player.cpp
#include "Player.h"
#include <algorithm>
#include <cmath>

using namespace Common;

Player::Player() {
    radius_ = 0.7f;
}

void Player::Update(float dt, const Input& in) {
    if (IsDead()) return;

    // WASDà⁄ìÆ (ÉJÉÅÉâÇÕ +Z ï˚å¸Çå¸Ç¢ÇƒÇ¢ÇÈ)
    VECTOR mv = VGet(0.0f, 0.0f, 0.0f);
    if (in.Down(KEY_INPUT_W)) mv.z += 1.0f;
    if (in.Down(KEY_INPUT_S)) mv.z -= 1.0f;
    if (in.Down(KEY_INPUT_D)) mv.x += 1.0f;
    if (in.Down(KEY_INPUT_A)) mv.x -= 1.0f;
    if (VSize(mv) > 0.0f) {
        mv = VNorm(mv);
        float scale = IsAttacking() ? 0.5f : 1.0f;     // çUåÇíÜÇÕè≠ÇµíxÇ≠Ç»ÇÈ
        pos_ = VAdd(pos_, VScale(mv, kSpeed * scale * dt));
        yaw_ = TurnToward(yaw_, std::atan2(mv.x, mv.z), 14.0f * dt);
        ClampToArena(pos_, radius_);
    }

    // SpaceÇ≈çUåÇ
    if (in.Pressed(KEY_INPUT_SPACE) && attackCd_ <= 0.0f) {
        attackTime_ = kAttackDuration;
        attackCd_ = kAttackCooldown;
    }
    attackTime_ = std::max(0.0f, attackTime_ - dt);
    attackCd_ = std::max(0.0f, attackCd_ - dt);
    invincibleTime_ = std::max(0.0f, invincibleTime_ - dt);
}

void Player::TakeDamage(float dmg) {
    if (invincibleTime_ > 0.0f || IsDead()) return;
    hp_ = std::max(0.0f, hp_ - dmg);
    invincibleTime_ = kInvincible;
}

bool Player::CanHit(const VECTOR& target, float targetRadius) const {
    VECTOR to = Flat(VSub(target, pos_));
    float d = VSize(to);
    if (d > kReach + targetRadius) return false;
    if (d < 1e-4f) return true;
    return VDot(Forward(), VScale(to, 1.0f / d)) >= std::cos(kHalfAngle);
}

void Player::Draw() const {
    // îÌíeå„ÇÃñ≥ìGíÜÇÕì_ñ≈
    if (invincibleTime_ > 0.0f && static_cast<int>(invincibleTime_ * 20.0f) % 2 == 0) return;

    unsigned int body = IsDead() ? GetColor(80, 80, 80) : GetColor(60, 140, 255);
    VECTOR base = VAdd(pos_, VGet(0.0f, 0.5f, 0.0f));
    VECTOR top = VAdd(pos_, VGet(0.0f, 1.3f, 0.0f));
    DrawCapsule3D(base, top, 0.5f, 12, body, GetColor(255, 255, 255), TRUE);

    VECTOR f = Forward();
    VECTOR c = VAdd(pos_, VGet(0.0f, 1.0f, 0.0f));
    DrawCone3D(VAdd(c, VScale(f, 1.3f)), VAdd(c, VScale(f, 0.6f)), 0.3f, 8,
        GetColor(255, 255, 255), GetColor(255, 255, 255), TRUE);

    // çUåÇÉGÉtÉFÉNÉg: êÓÇÃîÕàÕ + åïÇÃãOê’
    if (IsAttacking()) {
        VECTOR hand = VAdd(pos_, VGet(0.0f, 1.0f, 0.0f));
        const float edges[2] = { -kHalfAngle, kHalfAngle };
        for (float s : edges) {
            float a = yaw_ + s;
            DrawLine3D(hand, VAdd(hand, VGet(std::sin(a) * kReach, 0.0f, std::cos(a) * kReach)),
                GetColor(120, 255, 255));
        }
        float t = 1.0f - attackTime_ / kAttackDuration;       // 0 Å® 1
        float a = yaw_ + (-kHalfAngle + 2.0f * kHalfAngle * t);
        VECTOR tip = VAdd(hand, VGet(std::sin(a) * kReach, 0.0f, std::cos(a) * kReach));
        DrawCapsule3D(hand, tip, 0.12f, 8, GetColor(180, 255, 255), GetColor(255, 255, 255), TRUE);
    }
}