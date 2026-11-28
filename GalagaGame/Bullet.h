#pragma once
#include "Collision.h"

class Bullet
{
public:
    Bullet(float x, float y, float vx, float vy, bool playerOwned, int texture);
    void Update(float deltaTime);
    void Render() const;
    RectF Bounds() const;
    bool IsActive() const { return m_active; }
    bool IsPlayerBullet() const { return m_playerOwned; }
    void Deactivate() { m_active = false; }

private:
    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_vx = 0.0f;
    float m_vy = 0.0f;
    float m_width = 0.0f;
    float m_height = 0.0f;
    bool m_playerOwned = false;
    bool m_active = true;
    int m_texture = -1;
};
