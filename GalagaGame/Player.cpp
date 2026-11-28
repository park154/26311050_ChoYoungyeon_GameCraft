#include "Player.h"
#include "GameConfig.h"
#include "Input.h"
#include <glc2d.h>
#include <Windows.h>
#include <algorithm>

bool Player::Init()
{
    m_texture = g2_TextureLoad("resource/player.png", 0);
    Reset();
    return m_texture >= 0;
}

void Player::Reset()
{
    m_x = (GAME_WIDTH - m_width) * 0.5f;
    m_y = GAME_HEIGHT - 185.0f;
    m_hp = 3;
    m_shotCooldown = 0.0f;
    m_invulnerable = 0.0f;
}

void Player::Update(float dt)
{
    const bool left = Input::Held(VK_LEFT) || Input::Held('A');
    const bool right = Input::Held(VK_RIGHT) || Input::Held('D');

    if (left != right)
        m_x += (right ? 1.0f : -1.0f) * m_speed * dt;

    m_x = std::clamp(m_x, 0.0f, GAME_WIDTH - m_width);
    m_shotCooldown = max(0.0f, m_shotCooldown - dt);
    m_invulnerable = max(0.0f, m_invulnerable - dt);
}

bool Player::TryFire()
{
    if (!Input::Held(VK_SPACE) || m_shotCooldown > 0.0f)
        return false;

    m_shotCooldown = 0.22f;
    return true;
}

bool Player::OnHit()
{
    if (m_invulnerable > 0.0f || m_hp <= 0)
        return false;
    --m_hp;
    m_invulnerable = 1.35f;
    return true;
}

RectF Player::Bounds() const
{
    return { m_x + 22.0f, m_y + 22.0f,
             m_width - 44.0f, m_height - 42.0f };
}

void Player::Render() const
{
    if (m_texture < 0)
        return;

    const int width = g2_TextureWidth(m_texture);
    const int height = g2_TextureHeight(m_texture);
    if (width <= 0 || height <= 0)
        return;

    VEC2 position(m_x, m_y);
    VEC2 scale(m_width / width, m_height / height);
    g2_Draw2D(m_texture, nullptr, &position, &scale);
}

void Player::Release()
{
    if (m_texture >= 0)
    {
        g2_TextureRelease(m_texture);
        m_texture = -1;
    }
}
