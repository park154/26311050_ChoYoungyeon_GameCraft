#pragma once

struct RectF
{
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;
};

class Collision
{
public:
    static bool Intersects(const RectF& a, const RectF& b);
};
