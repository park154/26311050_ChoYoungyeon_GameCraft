#include "Game.h"
#include "Collision.h"
#include "GameConfig.h"
#include "GameText.h"
#include "Input.h"
#include <glc2d.h>
#include <Windows.h>
#include <algorithm>
#include <cmath>

namespace
{
    void ReleaseTexture(int& texture)
    {
        if (texture >= 0)
        {
            g2_TextureRelease(texture);
            texture = -1;
        }
    }

    void ReleaseSound(int& sound)
    {
        if (sound >= 0)
        {
            g2_SoundStop(sound);
            g2_SoundRelease(sound);
            sound = -1;
        }
    }
}

bool Game::Init()
{
    m_background = g2_TextureLoad("resource/background.png", 0);
    m_enemyBasic = g2_TextureLoad("resource/enemy_basic.png", 0);
    m_enemyShooter = g2_TextureLoad("resource/enemy_attack.png", 0);
    m_enemyDiver = g2_TextureLoad("resource/enemy_dive.png", 0);
    m_playerBullet = g2_TextureLoad("resource/bullet_player.png", 0);
    m_enemyBullet = g2_TextureLoad("resource/bullet_enemy.png", 0);

    m_explosionTexture = g2_TextureLoad("resource/explosion.png", 0);

    if (!m_player.Init() || m_background < 0 || m_enemyBasic < 0 ||
        m_enemyShooter < 0 || m_enemyDiver < 0 ||
        m_playerBullet < 0 || m_enemyBullet < 0)
        return false;

    m_titleFont = g2_FontCreate("Malgun Gothic", 104);
    m_mediumFont = g2_FontCreate("Malgun Gothic", 44);
    m_hudFont = g2_FontCreate("Malgun Gothic", 36);

    m_shotSound = g2_SoundLoad("resource/shot.wav");
    m_explosionSound = g2_SoundLoad("resource/explosion.wav");
    m_hitSound = g2_SoundLoad("resource/hit.wav");
    m_clearSound = g2_SoundLoad("resource/stage_clear.wav");
    m_bgm = g2_SoundLoad("resource/bgm.mp3");

    m_state = GameState::Title;
    return true;
}

void Game::StartGame()
{
    m_state = GameState::Playing;
    m_stage = 1;
    m_score = 0;
    m_elapsed = 0.0f;
    m_player.Reset();
    m_enemies.clear();
    m_bullets.clear();
    m_explosions.clear();
    SpawnStage();

    if (m_bgm >= 0)
    {
        g2_SoundStop(m_bgm);
        g2_SoundReset(m_bgm);
        g2_SoundPlay(m_bgm, true);
    }
}

void Game::SpawnStage()
{
    m_bullets.clear();
    m_stageSettings = Stage::GetSettings(m_stage);
    Stage::CreateEnemies(m_stage, m_enemies,
        m_enemyBasic, m_enemyShooter, m_enemyDiver);
    m_elapsed = 0.0f;
    m_stageNoticeTimer = 1.6f;
    m_stageTransitionTimer = -1.0f;
}

void Game::Update(float deltaTime)
{
    const float dt = std::clamp(deltaTime, 0.0f, 0.05f);

    if (Input::Pressed(VK_ESCAPE))
    {
        PostMessageW(g2_GetHwnd(), WM_CLOSE, 0, 0);
        return;
    }

    switch (m_state)
    {
    case GameState::Title:
    case GameState::GameOver:
    case GameState::Clear:
        if (Input::Pressed(VK_RETURN))
            StartGame();
        break;

    case GameState::Playing:
        UpdatePlaying(dt);
        break;
    }
}

void Game::UpdatePlaying(float dt)
{
    m_elapsed += dt;
    m_stageNoticeTimer = max(0.0f, m_stageNoticeTimer - dt);
    m_player.Update(dt);

    if (m_player.TryFire())
    {
        m_bullets.emplace_back(
            m_player.CenterX() - 9.5f,
            m_player.TopY() - 48.0f,
            0.0f, -1120.0f, true, m_playerBullet);

        if (m_shotSound >= 0)
        {
            g2_SoundReset(m_shotSound);
            g2_SoundPlay(m_shotSound);
        }
    }

    for (Enemy& enemy : m_enemies)
    {
        if (!enemy.IsAlive())
            continue;

        enemy.Update(dt, m_elapsed, m_player.CenterX(), m_stageSettings.enemySpeed);

        if (enemy.ShouldFire(m_stageSettings.fireInterval))
        {
            const float x = enemy.CenterX();
            const float y = enemy.CenterY();
            const float dx = m_player.CenterX() - x;
            const float dy = (m_player.TopY() + 50.0f) - y;
            const float distance = std::sqrt(dx * dx + dy * dy);

            if (distance > 1.0f)
            {
                const float speed = m_stageSettings.bulletSpeed;
                m_bullets.emplace_back(x - 12.5f, y,
                    dx * speed / distance, dy * speed / distance,
                    false, m_enemyBullet);
            }
        }
    }

    for (Bullet& bullet : m_bullets)
    {
        if (bullet.IsActive())
            bullet.Update(dt);
    }

    ResolveCollisions();
    UpdateExplosions(dt);

    if (m_player.GetHp() <= 0)
    {
        FinishGame(GameState::GameOver);
        return;
    }

    m_enemies.erase(
        std::remove_if(m_enemies.begin(), m_enemies.end(),
            [](const Enemy& enemy) { return !enemy.IsAlive(); }),
        m_enemies.end());

    m_bullets.erase(
        std::remove_if(m_bullets.begin(), m_bullets.end(),
            [](const Bullet& bullet) { return !bullet.IsActive(); }),
        m_bullets.end());

    if (m_enemies.empty())
    {
        if (m_stageTransitionTimer < 0.0f)
        {
            m_stageTransitionTimer = 1.5f;
        }
        else
        {
            m_stageTransitionTimer -= dt;
            if (m_stageTransitionTimer <= 0.0f)
            {
                if (m_stage < GAME_MAX_STAGE)
                {
                    ++m_stage;
                    SpawnStage();
                    if (m_clearSound >= 0)
                        g2_SoundPlay(m_clearSound);
                }
                else
                {
                    FinishGame(GameState::Clear);
                }
            }
        }
    }
}

void Game::ResolveCollisions()
{
    for (Bullet& bullet : m_bullets)
    {
        if (!bullet.IsActive())
            continue;

        if (bullet.IsPlayerBullet())
        {
            for (Enemy& enemy : m_enemies)
            {
                if (!enemy.IsAlive() ||
                    !Collision::Intersects(bullet.Bounds(), enemy.Bounds()))
                    continue;

                bullet.Deactivate();
                if (enemy.OnHit())
                {
                    m_score += enemy.ScoreValue();
                    SpawnExplosion(enemy.CenterX(), enemy.CenterY(), 155.0f);
                    if (m_explosionSound >= 0)
                    {
                        g2_SoundReset(m_explosionSound);
                        g2_SoundPlay(m_explosionSound);
                    }
                }
                break;
            }
        }
        else if (Collision::Intersects(bullet.Bounds(), m_player.Bounds()))
        {
            bullet.Deactivate();
            if (m_player.OnHit())
            {
                SpawnExplosion(m_player.CenterX(), m_player.TopY() + 55.0f, 145.0f);
                if (m_hitSound >= 0)
                {
                    g2_SoundReset(m_hitSound);
                    g2_SoundPlay(m_hitSound);
                }
            }
        }
    }

    for (Enemy& enemy : m_enemies)
    {
        if (enemy.IsAlive() && Collision::Intersects(enemy.Bounds(), m_player.Bounds()))
        {
            enemy.Kill();
            SpawnExplosion(enemy.CenterX(), enemy.CenterY(), 155.0f);
            if (m_player.OnHit() && m_hitSound >= 0)
            {
                g2_SoundReset(m_hitSound);
                g2_SoundPlay(m_hitSound);
            }
        }
    }
}

void Game::SpawnExplosion(float x, float y, float size)
{
    m_explosions.push_back({ x, y, 0.0f, size });
}

void Game::UpdateExplosions(float dt)
{
    for (ExplosionFx& explosion : m_explosions)
        explosion.age += dt;

    m_explosions.erase(
        std::remove_if(m_explosions.begin(), m_explosions.end(),
            [](const ExplosionFx& explosion) { return explosion.age >= 0.32f; }),
        m_explosions.end());
}

void Game::StopBgm()
{
    if (m_bgm >= 0)
        g2_SoundStop(m_bgm);
}

void Game::FinishGame(GameState result)
{
    StopBgm();
    m_state = result;
    if (result == GameState::Clear && m_clearSound >= 0)
        g2_SoundPlay(m_clearSound);
}

void Game::RenderExplosion(const ExplosionFx& explosion) const
{
    if (m_explosionTexture < 0)
        return;

    const int width = g2_TextureWidth(m_explosionTexture);
    const int height = g2_TextureHeight(m_explosionTexture);
    if (width <= 0 || height <= 0)
        return;

    VEC2 position(explosion.x - explosion.size * 0.5f,
        explosion.y - explosion.size * 0.5f);
    VEC2 scale(explosion.size / width, explosion.size / height);
    g2_Draw2D(m_explosionTexture, nullptr, &position, &scale);
}

void Game::RenderPlaying() const
{
    if (m_background >= 0)
    {
        const int width = g2_TextureWidth(m_background);
        const int height = g2_TextureHeight(m_background);
        if (width > 0 && height > 0)
        {
            VEC2 position(0.0f, 0.0f);
            VEC2 scale(GAME_WIDTH / width, GAME_HEIGHT / height);
            g2_Draw2D(m_background, nullptr, &position, &scale);
        }
    }

    for (const Enemy& enemy : m_enemies)
        enemy.Render();
    for (const Bullet& bullet : m_bullets)
        bullet.Render();
    m_player.Render();
    for (const ExplosionFx& explosion : m_explosions)
        RenderExplosion(explosion);

    if (m_hudFont >= 0)
    {
        g2_FontDrawText(m_hudFont, { 22, 25 }, 0xFFFFFFFF,
            ToGameText(L"점수 %06d").c_str(), m_score);
        g2_FontDrawText(m_hudFont, { 370, 25 }, 0xFFFFFFFF,
            ToGameText(L"스테이지 %d / %d").c_str(), m_stage, GAME_MAX_STAGE);
        g2_FontDrawText(m_hudFont, { 780, 25 }, 0xFFFFE0E0,
            ToGameText(L"체력 %d").c_str(), m_player.GetHp());
    }

    if (m_mediumFont >= 0 && m_stageNoticeTimer > 0.0f)
        g2_FontDrawText(m_mediumFont, { 380, 760 }, 0xFFFFFF77,
            ToGameText(L"스테이지 %d").c_str(), m_stage);

    if (m_mediumFont >= 0 && m_stageTransitionTimer >= 0.0f)
        g2_FontDrawText(m_mediumFont, { 340, 760 }, 0xFF66EEFF,
            ToGameText(L"스테이지 클리어").c_str());
}

void Game::Render()
{
    switch (m_state)
    {
    case GameState::Title:
        if (m_titleFont >= 0)
            g2_FontDrawText(m_titleFont, { 350, 505 }, 0xFF8BDFFF,
                ToGameText(L"갤러그").c_str());
        if (m_mediumFont >= 0)
        {
            g2_FontDrawText(m_mediumFont, { 330, 830 }, 0xFFFFE36B,
                ToGameText(L"엔터 키를 눌러 시작").c_str());
            g2_FontDrawText(m_mediumFont, { 307, 965 }, 0xFFB5CFFF,
                ToGameText(L"이동: A / D 또는 방향키").c_str());
            g2_FontDrawText(m_mediumFont, { 350, 1035 }, 0xFFB5CFFF,
                ToGameText(L"발사: 스페이스바").c_str());
        }
        break;

    case GameState::Playing:
        RenderPlaying();
        break;

    case GameState::GameOver:
        if (m_titleFont >= 0)
            g2_FontDrawText(m_titleFont, { 240, 530 }, 0xFFFF7575,
                ToGameText(L"게임 오버").c_str());
        if (m_mediumFont >= 0)
        {
            g2_FontDrawText(m_mediumFont, { 295, 795 }, 0xFFFFFFFF,
                ToGameText(L"최종 점수 %06d").c_str(), m_score);
            g2_FontDrawText(m_mediumFont, { 250, 925 }, 0xFFFFE36B,
                ToGameText(L"엔터 키로 다시 시작").c_str());
        }
        break;

    case GameState::Clear:
        if (m_titleFont >= 0)
            g2_FontDrawText(m_titleFont, { 190, 530 }, 0xFF86FFB6,
                ToGameText(L"게임 클리어").c_str());
        if (m_mediumFont >= 0)
        {
            g2_FontDrawText(m_mediumFont, { 295, 795 }, 0xFFFFFFFF,
                ToGameText(L"최종 점수 %06d").c_str(), m_score);
            g2_FontDrawText(m_mediumFont, { 250, 925 }, 0xFFFFE36B,
                ToGameText(L"엔터 키로 다시 시작").c_str());
        }
        break;
    }
}

void Game::Release()
{
    StopBgm();
    m_enemies.clear();
    m_bullets.clear();
    m_explosions.clear();
    m_player.Release();
    ReleaseTexture(m_background);
    ReleaseTexture(m_enemyBasic);
    ReleaseTexture(m_enemyShooter);
    ReleaseTexture(m_enemyDiver);
    ReleaseTexture(m_playerBullet);
    ReleaseTexture(m_enemyBullet);
    ReleaseTexture(m_explosionTexture);
    ReleaseSound(m_shotSound);
    ReleaseSound(m_explosionSound);
    ReleaseSound(m_hitSound);
    ReleaseSound(m_clearSound);
    ReleaseSound(m_bgm);
}
