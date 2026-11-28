#pragma once

#include "Collision.h"

enum class EnemyKind
{
    Basic,
    Shooter,
    Diver
};

class Enemy
{
public:
    Enemy(EnemyKind kind, float x, float y, float phase, int texture);
    void Update(float deltaTime, float elapsed, float playerX, float speedFactor);
    void Render() const;
    bool ShouldFire(float intervalFactor);
    bool OnHit();
    void Kill() { m_hp = 0; }
    bool IsAlive() const { return m_hp > 0; }
    int ScoreValue() const;
    float CenterX() const { return m_x + m_size * 0.5f; }
    float CenterY() const { return m_y + m_size * 0.5f; }
    RectF Bounds() const;

private:
    EnemyKind m_kind;
    int m_texture = -1;
    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_baseX = 0.0f;
    float m_baseY = 0.0f;
    float m_size = 100.0f;
    float m_phase = 0.0f;
    float m_fireTimer = 0.0f;
    float m_diveTimer = 0.0f;
    float m_diveVx = 0.0f;
    bool m_diving = false;
    int m_hp = 1;
};
