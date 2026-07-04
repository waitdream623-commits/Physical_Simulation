#include "ball.h"

Ball::Ball(float x, float y, float radius, float vx, float vy, float gravity, float restitution)
{
    this->x = x;
    this->y = y;
    this->radius = radius;
    this->vx = vx;
    this->vy = vy;
    this->gravity = gravity;
    this->restitution = restitution;
    this->initX = x;
    this->initY = y;
}

void Ball::update()
{
    // Gravity
    this->vy += this->gravity;
    this->x += this->vx* GetFrameTime() * 60;
    this->y += this->vy* GetFrameTime() * 60;

    // Wall bouncing with restitution
    int sw = GetScreenWidth()-200;
    int sh = GetScreenHeight();

    if (this->x - this->radius <= 0) {
        this->x = this->radius;
        this->vx = -this->vx * this->restitution;
    }
    if (this->x + this->radius >= sw) {
        this->x = sw - this->radius;
        this->vx = -this->vx * this->restitution;
    }
    if (this->y - this->radius <= 0) {
        this->y = this->radius;
        this->vy = -this->vy * this->restitution;
    }
    if (this->y + this->radius >= sh) {
        this->y = sh - this->radius;
        this->vy = -this->vy * this->restitution;
    }

}

void Ball::draw()
{
    DrawCircle((int)this->x, (int)this->y, this->radius, MAROON);

    // --- 速度矢量箭头 ---
    float speed = sqrt(this->vx * this->vx + this->vy * this->vy);
    if (speed > 0.1f) {
        float scale = 3.0f;  // 放大系数，让箭头可见
        Vector2 start = { this->x, this->y };
        Vector2 end   = { this->x + this->vx * scale, this->y + this->vy * scale };

        // 箭头线
        DrawLineEx(start, end, 2.0f, BLUE);

        // 箭头尖端两翼
        float angle = atan2f(this->vy, this->vx);
        float arrowLen = 8.0f;
        Vector2 tip1 = { end.x - arrowLen * cosf(angle - 0.5f),
                         end.y - arrowLen * sinf(angle - 0.5f) };
        Vector2 tip2 = { end.x - arrowLen * cosf(angle + 0.5f),
                         end.y - arrowLen * sinf(angle + 0.5f) };
        DrawLineEx(end, tip1, 2.0f, BLUE);
        DrawLineEx(end, tip2, 2.0f, BLUE);
    }
}

