// Enemy.cpp
#include "Enemy.h"
#include "WanderBehavior.h"
#include "FlankBehavior.h"
#include "ChaseBehavior.h"
#include <algorithm>
#include <cmath>

using namespace Common;

Enemy::Enemy(const VECTOR& pos, float flankAngle, float speedMul)
    : flankAngle_(flankAngle), speed_(kBaseSpeed* speedMul) {
    pos_ = pos;
    radius_ = 0.7f;
    behaviors_[static_cast<int>(State::Wander)] = std::make_unique<WanderBehavior>();
    behaviors_[static_cast<int>(State::Flank)] = std::make_unique<FlankBehavior>();
    behaviors_[static_cast<int>(State::Chase)] = std::make_unique<ChaseBehavior>();
}

IEnemyBehavior& Enemy::Current() {
    return *behaviors_[static_cast<int>(state_)];
}

bool Enemy::ConsumeHit() {
    bool h = pendingHit_;
    pendingHit_ = false;
    return h;
}

void Enemy::ChangeState(State next, const AIContext& ctx) {
    state_ = next;
    Current().OnEnter(*this, ctx);
}

void Enemy::Update(float dt, const AIContext& ctx) {
    if (!started_) { Current().OnEnter(*this, ctx); started_ = true; }

    cooldown_ = std::max(0.0f, cooldown_ - dt);
    float d = Dist(pos_, ctx.playerPos);

    // --- çUåÇÇÃó\îıìÆçÏíÜÇÕìÆÇ©Ç∏Ç…ÉvÉåÉCÉÑÅ[ÇÃï˚Çå¸Ç≠ ---
    if (windup_ > 0.0f) {
        VECTOR to = Flat(VSub(ctx.playerPos, pos_));
        if (VSize(to) > 1e-4f) yaw_ = std::atan2(to.x, to.z);
        windup_ -= dt;
        if (windup_ <= 0.0f) { pendingHit_ = true; cooldown_ = kAttackCooldown; }
        return;
    }

    // --- èÛë‘ëJà⁄ ---
    switch (state_) {
    case State::Wander:
        if (d < kDetectRange)
            ChangeState(std::fabs(flankAngle_) > 0.01f ? State::Flank : State::Chase, ctx);
        break;
    case State::Flank:
        if (d > kLoseRange) ChangeState(State::Wander, ctx);
        else if (d < kAttackRange * 1.5f || Current().IsFinished(*this, ctx)) ChangeState(State::Chase, ctx);
        break;
    case State::Chase:
        if (d > kLoseRange) ChangeState(State::Wander, ctx);
        break;
    }

    // --- çUåÇäJén ---
    if (state_ != State::Wander && d < kAttackRange && cooldown_ <= 0.0f) {
        windup_ = kWindupTime;
        return;
    }

    // --- à⁄ìÆ ---
    VECTOR dir = Current().Direction(*this, ctx, dt);
    if (VSize(dir) > 1e-4f) {
        pos_ = VAdd(pos_, VScale(dir, speed_ * Current().SpeedScale() * dt));
        yaw_ = TurnToward(yaw_, std::atan2(dir.x, dir.z), 10.0f * dt);
    }
    ClampToArena(pos_, radius_);
}

void Enemy::Draw() const {
    unsigned int col;
    switch (state_) {
    case State::Wander: col = GetColor(120, 160, 120); break;  // óŒäD = úpúj
    case State::Flank:  col = GetColor(255, 150, 40);  break;  // ûÚ   = âÒÇËçûÇ›
    default:            col = GetColor(220, 50, 50);   break;  // ê‘   = í«ê’
    }
    if (windup_ > 0.0f && static_cast<int>(windup_ * 20.0f) % 2 == 0) col = GetColor(255, 255, 255);

    VECTOR c = VAdd(pos_, VGet(0.0f, 0.9f, 0.0f));
    DrawSphere3D(c, radius_, 16, col, GetColor(255, 255, 255), TRUE);
    VECTOR f = Forward();
    DrawCone3D(VAdd(c, VScale(f, 1.4f)), VAdd(c, VScale(f, 0.6f)), 0.3f, 8,
        GetColor(255, 240, 80), GetColor(255, 255, 255), TRUE);
}