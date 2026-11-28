#pragma once

#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "Stage.h"
#include <vector>

enum class GameState
{
    Title,
    Playing,
    GameOver,
    Clear
};

struct ExplosionFx
{
    float x = 0.0f;
    float y = 0.0f;
    float age = 0.0f;
    float size = 150.0f;
};

class Game
{
public:
    Game() = default;
    ~Game() = default;

    bool Init();
    void Update(float deltaTime);
    void Render();
    void Release();

private:
    GameState m_state = GameState::Title;
    Player m_player;
    std::vector<Enemy> m_enemies;
    std::vector<Bullet> m_bullets;
    std::vector<ExplosionFx> m_explosions;

    int m_background = -1;
    int m_enemyBasic = -1;
    int m_enemyShooter = -1;
    int m_enemyDiver = -1;
    int m_playerBullet = -1;
    int m_enemyBullet = -1;
    int m_explosionTexture = -1;

    int m_titleFont = -1;
    int m_mediumFont = -1;
    int m_hudFont = -1;

    int m_shotSound = -1;
    int m_explosionSound = -1;
    int m_hitSound = -1;
    int m_clearSound = -1;
    int m_bgm = -1;

    int m_score = 0;
    int m_stage = 1;
    float m_elapsed = 0.0f;
    float m_stageNoticeTimer = 0.0f;
    float m_stageTransitionTimer = -1.0f;
    StageSettings m_stageSettings;

    void StartGame();
    void SpawnStage();
    void UpdatePlaying(float dt);
    void ResolveCollisions();
    void UpdateExplosions(float dt);
    void SpawnExplosion(float x, float y, float size);
    void FinishGame(GameState result);
    void StopBgm();
    void RenderPlaying() const;
    void RenderExplosion(const ExplosionFx& explosion) const;
};
