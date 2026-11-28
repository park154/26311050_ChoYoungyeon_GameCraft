#include "Bullet.h"
#include "GameConfig.h"
#include <glc2d.h>

Bullet::Bullet(float x, float y, float vx, float vy,
    bool playerOwned, int texture)
    : m_x(x), m_y(y), m_vx(vx), m_vy(vy),
      m_width(playerOwned ? 19.0f : 25.0f),
      m_height(playerOwned ? 49.0f : 44.0f),
      m_playerOwned(playerOwned), m_texture(texture)
{
}

void Bullet::Update(float dt)
{
    m_x += m_vx * dt;
    m_y += m_vy * dt;

    if (m_x < -m_width || m_x > GAME_WIDTH + m_width ||
        m_y < -m_height || m_y > GAME_HEIGHT + m_height)
        m_active = false;
}

RectF Bullet::Bounds() const
{
    return { m_x + 4.0f, m_y + 4.0f,
             m_width - 8.0f, m_height - 8.0f };
}

void Bullet::Render() const
{
    if (!m_active || m_texture < 0)
        return;

    const int width = g2_TextureWidth(m_texture);
    const int height = g2_TextureHeight(m_texture);
    if (width <= 0 || height <= 0)
        return;

    VEC2 position(m_x, m_y);
    VEC2 scale(m_width / width, m_height / height);
    g2_Draw2D(m_texture, nullptr, &position, &scale);
}
