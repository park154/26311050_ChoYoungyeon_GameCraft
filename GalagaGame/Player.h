#pragma once
#include "Collision.h"

class Player
{
public:
    bool Init();
    void Reset();
    void Update(float deltaTime);
    void Render() const;
    void Release();

    bool TryFire();
    bool OnHit();
    int GetHp() const { return m_hp; }
    float CenterX() const { return m_x + m_width * 0.5f; }
    float TopY() const { return m_y; }
    RectF Bounds() const;

private:
    int m_texture = -1;
    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_width = 106.0f;
    float m_height = 106.0f;
    float m_speed = 610.0f;
    float m_shotCooldown = 0.0f;
    float m_invulnerable = 0.0f;
    int m_hp = 3;
};
