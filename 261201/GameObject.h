// GameObject.h : 位置・向き・半径を持つ全オブジェクトの基底クラス
#pragma once
#include "Common.h"
#include <cmath>

class GameObject {
public:
    virtual ~GameObject() = default;
    virtual void Draw() const = 0;

    const VECTOR& Pos() const { return pos_; }
    VECTOR Forward() const { return VGet(std::sin(yaw_), 0.0f, std::cos(yaw_)); }  // 前方 = (sin, 0, cos)
    float  Radius() const { return radius_; }
    bool   IsAlive() const { return alive_; }
    void   Translate(const VECTOR& v) { pos_ = VAdd(pos_, v); }

protected:
    VECTOR pos_ = VGet(0.0f, 0.0f, 0.0f);
    float  yaw_ = 0.0f;     // Y軸回りの角度
    float  radius_ = 0.7f;
    bool   alive_ = true;
};