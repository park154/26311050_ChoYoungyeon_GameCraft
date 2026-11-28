#include "Collision.h"

bool Collision::Intersects(const RectF& a, const RectF& b)
{
    return a.x < b.x + b.w &&
           a.x + a.w > b.x &&
           a.y < b.y + b.h &&
           a.y + a.h > b.y;
}
