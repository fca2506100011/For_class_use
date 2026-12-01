// Camera.h : プレイヤーを斜め上から追従するカメラ
#pragma once
#include "Common.h"

class Camera {
public:
    void Snap(const VECTOR& target);                      // 即座に注視点を合わせる
    void Update(const VECTOR& target, float dt);          // なめらかに追従
    void Apply() const;                                   // DxLibへカメラ設定を反映

private:
    VECTOR target_ = VGet(0.0f, 0.0f, 0.0f);
};