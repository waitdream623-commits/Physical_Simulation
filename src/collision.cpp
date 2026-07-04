#include "collision.h"
#include <cmath>
bool CheckCollision(Ball ball1, Ball ball2)
{
    float dx = ball1.x - ball2.x;
    float dy = ball1.y - ball2.y;
    float distance = sqrt(dx * dx + dy * dy);
    return distance < (ball1.radius + ball2.radius);
}