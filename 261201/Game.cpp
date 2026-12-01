// Game.cpp
#include "Game.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace Common;

Game::Game() : rng_(std::random_device{}()) {
    Reset();
}

void Game::Reset() {
    player_ = Player();
    enemies_.clear();
    effects_.clear();
    score_ = 0;
    spawnTimer_ = kSpawnInterval;
    phase_ = Phase::Playing;
    camera_.Snap(player_.Pos());
    for (int i = 0; i < 4; ++i) SpawnEnemy();
}

void Game::SpawnEnemy() {
    VECTOR p = VGet(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 20; ++i) {            // プレイヤーから離れた場所に出現
        p = VGet(RandF(rng_, -kArenaHalf + 3, kArenaHalf - 3), 0.0f,
            RandF(rng_, -kArenaHalf + 3, kArenaHalf - 3));
        if (Dist(p, player_.Pos()) >= 20.0f) break;
    }
    // 回り込み角度: 0=直進型 / ±90°=横 / 180°=真後ろ / ±135°=斜め後ろ
    static const float angles[] = { 0.0f, kPi * 0.5f, -kPi * 0.5f, kPi, kPi * 0.75f, -kPi * 0.75f };
    float a = angles[std::uniform_int_distribution<int>(0, 5)(rng_)];
    enemies_.push_back(std::make_unique<Enemy>(p, a, RandF(rng_, 0.9f, 1.15f)));
}

void Game::Update(float dt) {
    input_.Update();

    if (phase_ == Phase::GameOver) {
        if (input_.Pressed(KEY_INPUT_RETURN)) Reset();
        UpdateEffects(dt);
        camera_.Update(player_.Pos(), dt);
        return;
    }

    player_.Update(dt, input_);

    // 敵の更新 (AIはプレイヤーの位置・向きを参照する)
    AIContext ctx{ player_.Pos(), player_.Forward(), &rng_ };
    for (auto& e : enemies_) e->Update(dt, ctx);
    SeparateEnemies();

    ResolvePlayerAttack();
    ResolveEnemyAttacks();
    RemoveDeadEnemies();

    // 敵の補充
    spawnTimer_ -= dt;
    if (spawnTimer_ <= 0.0f) {
        spawnTimer_ = kSpawnInterval;
        if (enemies_.size() < kMaxEnemies) SpawnEnemy();
    }

    UpdateEffects(dt);
    camera_.Update(player_.Pos(), dt);

    if (player_.IsDead()) phase_ = Phase::GameOver;   // HPが0でゲームオーバー
}

void Game::ResolvePlayerAttack() {
    if (!player_.IsAttacking()) return;
    for (auto& e : enemies_) {
        if (e->IsAlive() && player_.CanHit(e->Pos(), e->Radius())) {
            e->Kill();                                  // 一撃で倒れる
            effects_.push_back({ e->Pos(), Effect::kLife });
            ++score_;
        }
    }
}

void Game::ResolveEnemyAttacks() {
    for (auto& e : enemies_) {
        if (e->IsAlive() && e->ConsumeHit() &&
            Dist(e->Pos(), player_.Pos()) < e->AttackRange() + player_.Radius() + 0.5f) {
            player_.TakeDamage(kEnemyDamage);
        }
    }
}

void Game::RemoveDeadEnemies() {
    enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(),
        [](const std::unique_ptr<Enemy>& e) { return !e->IsAlive(); }),
        enemies_.end());
}

void Game::SeparateEnemies() {
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        for (std::size_t j = i + 1; j < enemies_.size(); ++j) {
            VECTOR d = Flat(VSub(enemies_[i]->Pos(), enemies_[j]->Pos()));
            float len = VSize(d);
            float minDist = enemies_[i]->Radius() + enemies_[j]->Radius();
            if (len < minDist && len > 1e-4f) {
                VECTOR push = VScale(d, (minDist - len) * 0.5f / len);
                enemies_[i]->Translate(push);
                enemies_[j]->Translate(VScale(push, -1.0f));
            }
        }
    }
}

void Game::UpdateEffects(float dt) {
    for (auto& fx : effects_) fx.life -= dt;
    effects_.erase(std::remove_if(effects_.begin(), effects_.end(),
        [](const Effect& fx) { return fx.life <= 0.0f; }), effects_.end());
}

void Game::Draw() {
    camera_.Apply();
    DrawField();
    for (const auto& e : enemies_) e->Draw();
    player_.Draw();
    for (const auto& fx : effects_) {
        float t = 1.0f - fx.life / Effect::kLife;
        unsigned int col = GetColor(255, 220, 100);
        DrawSphere3D(VAdd(fx.pos, VGet(0.0f, 1.0f, 0.0f)), 0.5f + t * 2.5f, 10, col, col, FALSE);
    }
    DrawHud();
}

void Game::DrawField() const {
    const float H = kArenaHalf;
    // 床
    DrawCube3D(VGet(-H, -0.5f, -H), VGet(H, 0.0f, H), GetColor(45, 50, 60), GetColor(0, 0, 0), TRUE);
    // グリッド
    for (float v = -H; v <= H + 0.01f; v += 5.0f) {
        DrawLine3D(VGet(v, 0.02f, -H), VGet(v, 0.02f, H), GetColor(70, 76, 90));
        DrawLine3D(VGet(-H, 0.02f, v), VGet(H, 0.02f, v), GetColor(70, 76, 90));
    }
    // 外壁
    unsigned int wall = GetColor(110, 110, 130), spc = GetColor(0, 0, 0);
    DrawCube3D(VGet(-H - 1, 0, -H - 1), VGet(H + 1, 1.5f, -H), wall, spc, TRUE);
    DrawCube3D(VGet(-H - 1, 0, H), VGet(H + 1, 1.5f, H + 1), wall, spc, TRUE);
    DrawCube3D(VGet(-H - 1, 0, -H), VGet(-H, 1.5f, H), wall, spc, TRUE);
    DrawCube3D(VGet(H, 0, -H), VGet(H + 1, 1.5f, H), wall, spc, TRUE);
}

void Game::DrawHud() const {
    // 被弾フラッシュ
    float flash = player_.HitFlashRatio();
    if (flash > 0.0f) {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(110 * flash));
        DrawBox(0, 0, kScreenW, kScreenH, GetColor(255, 0, 0), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }

    // HPバー
    float ratio = player_.Hp() / Player::kMaxHp;
    DrawBox(20, 20, 320, 44, GetColor(60, 60, 60), TRUE);
    DrawBox(20, 20, 20 + static_cast<int>(300 * ratio), 44,
        ratio > 0.3f ? GetColor(60, 220, 90) : GetColor(230, 60, 60), TRUE);
    DrawBox(20, 20, 320, 44, GetColor(255, 255, 255), FALSE);
    DrawFormatString(26, 24, GetColor(255, 255, 255), "HP %d / %d",
        static_cast<int>(std::ceil(player_.Hp())), static_cast<int>(Player::kMaxHp));

    DrawFormatString(20, 56, GetColor(255, 255, 255), "SCORE : %d", score_);
    DrawFormatString(20, 76, GetColor(255, 255, 255), "ENEMY : %d", static_cast<int>(enemies_.size()));

    // 凡例
    DrawString(20, kScreenH - 70, "Enemy color:  Gray = Wander   Orange = Flank   Red = Chase", GetColor(200, 200, 200));
    DrawString(20, kScreenH - 50, "[W][A][S][D] Move   [Space] Attack   [Esc] Quit", GetColor(200, 200, 200));

    if (phase_ == Phase::GameOver) {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 140);
        DrawBox(0, 0, kScreenW, kScreenH, GetColor(0, 0, 0), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

        int oldSize = GetFontSize();
        SetFontSize(56);
        DrawCenteredString(kScreenH / 2 - 80, "GAME OVER", GetColor(255, 80, 80));
        SetFontSize(28);
        char buf[64];
        std::snprintf(buf, sizeof(buf), "SCORE : %d", score_);
        DrawCenteredString(kScreenH / 2, buf, GetColor(255, 255, 255));
        DrawCenteredString(kScreenH / 2 + 50, "Press ENTER to restart", GetColor(255, 255, 255));
        SetFontSize(oldSize);
    }
}