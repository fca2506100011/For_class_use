// ChaseBehavior.cpp
#include "ChaseBehavior.h"
#include "Enemy.h"

using namespace Common;

VECTOR ChaseBehavior::Direction(const Enemy& e, const AIContext& ctx, float) {
    VECTOR to = Flat(VSub(ctx.playerPos, e.Pos()));
    if (VSize(to) < e.AttackRange() * 0.8f) return VGet(0.0f, 0.0f, 0.0f);  // ‹ß‚Ã‚«‚·‚¬‚È‚¢
    return SafeNorm(to);
}