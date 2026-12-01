// Effect.h : 撃破エフェクト (広がる球の輪郭)
#pragma once
#include "Common.h"

struct Effect {
    static constexpr float kLife = 0.5f;
    VECTOR pos;
    float  life = kLife;
};