#include "Enemy.h"
#include "GameConfig.h"
#include <glc2d.h>
#include <algorithm>
#include <cmath>

Enemy::Enemy(EnemyKind kind, float x, float y, float phase, int texture)
    : m_kind(kind), m_texture(texture), m_x(x), m_y(y),
      m_baseX(x), m_baseY(y), m_phase(phase)
{
    if (m_kind == EnemyKind::Shooter)
        m_size = 110.0f;
    if (m_kind == EnemyKind::Diver)
        m_size = 100.0f;
    m_fireTimer = 1.6f + phase * 0.5f;
    m_diveTimer = 2.5f + phase * 0.8f;
}

void Enemy::Update(float dt, float elapsed, float playerX, float speedFactor)
{
    const float t = elapsed * speedFactor + m_phase;

    if (m_kind == EnemyKind::Basic)
    {
        m_x = m_baseX + std::sin(t * 1.3f) * 40.0f;
        m_y = m_baseY;
    }
    else if (m_kind == EnemyKind::Shooter)
    {
        m_x = m_baseX + std::sin(t * 1.15f) * 45.0f;
        m_y = m_baseY;
        m_fireTimer -= dt;
    }
    else if (!m_diving)
    {
        m_x = m_baseX + std::sin(t * 1.6f) * 35.0f;
        m_y = m_baseY;
        m_diveTimer -= dt;
        if (m_diveTimer <= 0.0f)
        {
            m_diving = true;
            m_diveVx = std::clamp((playerX - CenterX()) * 0.55f, -320.0f, 320.0f);
        }
    }
    else
    {
        m_x += m_diveVx * dt * speedFactor;
        m_y += 650.0f * dt * speedFactor;
        m_x = std::clamp(m_x, 0.0f, GAME_WIDTH - m_size);
        if (m_y > GAME_HEIGHT + m_size)
        {
            m_diving = false;
            m_diveTimer = 3.0f + m_phase * 0.6f;
            m_x = m_baseX;
            m_y = m_baseY;
        }
    }
}

bool Enemy::ShouldFire(float intervalFactor)
{
    if (m_kind != EnemyKind::Shooter || !IsAlive() || m_fireTimer > 0.0f)
        return false;
    m_fireTimer = (1.85f + m_phase * 0.3f) * intervalFactor;
    return true;
}

bool Enemy::OnHit()
{
    if (m_hp <= 0)
        return false;
    --m_hp;
    return m_hp == 0;
}

int Enemy::ScoreValue() const
{
    switch (m_kind)
    {
    case EnemyKind::Basic: return 100;
    case EnemyKind::Shooter: return 150;
    case EnemyKind::Diver: return 200;
    }
    return 0;
}

RectF Enemy::Bounds() const
{
    return { m_x + 18.0f, m_y + 20.0f, m_size - 36.0f, m_size - 38.0f };
}

void Enemy::Render() const
{
    if (!IsAlive() || m_texture < 0)
        return;

    const int width = g2_TextureWidth(m_texture);
    const int height = g2_TextureHeight(m_texture);
    if (width <= 0 || height <= 0)
        return;

    VEC2 position(m_x, m_y);
    VEC2 scale(m_size / width, m_size / height);
    g2_Draw2D(m_texture, nullptr, &position, &scale);
}
