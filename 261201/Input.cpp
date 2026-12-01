// Input.cpp
#include "Common.h"
#include "Input.h"
#include <cstring>

void Input::Update() {
    std::memcpy(prev_, cur_, sizeof(cur_));
    GetHitKeyStateAll(cur_);
}

bool Input::Down(int key) const { return cur_[key] != 0; }

bool Input::Pressed(int key) const { return cur_[key] != 0 && prev_[key] == 0; }