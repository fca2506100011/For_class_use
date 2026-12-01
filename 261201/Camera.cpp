// Camera.cpp
#include "Camera.h"
#include <algorithm>

void Camera::Snap(const VECTOR& target) {
    target_ = target;
}

void Camera::Update(const VECTOR& target, float dt) {
    target_ = VAdd(target_, VScale(VSub(target, target_), std::min(1.0f, 6.0f * dt)));
}

void Camera::Apply() const {
    SetCameraNearFar(1.0f, 300.0f);
    SetCameraPositionAndTarget_UpVecY(VAdd(target_, VGet(0.0f, 22.0f, -16.0f)), target_);
}