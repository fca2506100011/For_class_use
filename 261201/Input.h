// Input.h : キー入力管理
#pragma once

class Input {
public:
    void Update();                       // 毎フレーム1回呼ぶ
    bool Down(int key) const;            // 押されている間 true
    bool Pressed(int key) const;         // 押された瞬間だけ true

private:
    char cur_[256] = {};
    char prev_[256] = {};
};