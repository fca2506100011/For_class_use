// Game.h : ƒQ[ƒ€‘S‘Ì‚ÌŠÇ— (XV / •`‰æ / “–‚½‚è”»’è / “G‚ÌoŒ» / ƒQ[ƒ€ƒI[ƒo[)
#pragma once
#include "Camera.h"
#include "Effect.h"
#include "Enemy.h"
#include "Input.h"
#include "Player.h"
#include <cstddef>
#include <memory>
#include <random>
#include <vector>

class Game {
public:
    Game();

    void Update(float dt);
    void Draw();

private:
    enum class Phase { Playing, GameOver };

    static constexpr float       kEnemyDamage = 10.0f;
    static constexpr float       kSpawnInterval = 2.5f;
    static constexpr std::size_t kMaxEnemies = 10;

    void Reset();
    void SpawnEnemy();
    void SeparateEnemies();                 // “G“¯m‚Ìd‚È‚è‰ğÁ
    void UpdateEffects(float dt);
    void ResolvePlayerAttack();             // ƒvƒŒƒCƒ„[‚ÌUŒ‚ ¨ “G‚ğŒ‚”j
    void ResolveEnemyAttacks();             // “G‚ÌUŒ‚ ¨ ƒvƒŒƒCƒ„[‚ÌHPŒ¸­
    void RemoveDeadEnemies();

    void DrawField() const;
    void DrawHud() const;

    Phase  phase_ = Phase::Playing;
    Input  input_;
    Player player_;
    Camera camera_;
    std::vector<std::unique_ptr<Enemy>> enemies_;
    std::vector<Effect> effects_;
    std::mt19937 rng_;
    float spawnTimer_ = 0.0f;
    int   score_ = 0;
};