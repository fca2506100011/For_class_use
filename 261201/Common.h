// Common.h : 定数・共通ユーティリティ関数
#pragma once
#ifndef NOMINMAX
#define NOMINMAX            // Windows.h の min/max マクロ対策 (他ファイルより先に Common.h を include すること)
#endif
#include "DxLib.h"
#include <random>

namespace Common {

	constexpr float kPi = 3.14159265f;
	constexpr float kArenaHalf = 40.0f;   // 闘技場の半分の広さ
	constexpr int   kScreenW = 1280;
	constexpr int   kScreenH = 720;

	VECTOR Flat(VECTOR v);                                  // Y成分を無視した水平ベクトル
	float  Dist(const VECTOR& a, const VECTOR& b);          // 水平距離
	VECTOR SafeNorm(const VECTOR& v);                       // ゼロベクトルでも安全な正規化
	float  WrapPi(float a);                                 // 角度を -π〜π に収める
	float  TurnToward(float cur, float target, float maxStep);  // cur を target へ maxStep だけ回す
	float  RandF(std::mt19937& rng, float a, float b);      // a〜b の乱数
	void   ClampToArena(VECTOR& p, float margin);           // 闘技場内に収める
	void   DrawCenteredString(int y, const char* s, unsigned int color);

}  // namespace Common