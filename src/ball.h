#pragma once

#include <raylib.h>
#include <math.h>
class Ball {
private:
    float x;
    float y;
    float radius;
    float vx;
    float vy;
    float gravity;
    float restitution;
    float initX, initY;  // 初始位置（用于位移和势能计算）

public:
    Ball(float x, float y, float radius, float vx = 3.0f, float vy = 3.0f, float gravity = 0.5f, float restitution = 1.0f);
    void update();
    void draw();
    friend bool CheckCollision(Ball ball1, Ball ball2);
    void bounce() {
        this->vx = -this->vx;
        this->vy = -this->vy;
    }
    Vector2 getPosition() const { return {x, y}; }
    float getRadius() const { return radius; }
    float getVX() const { return vx; }
    float getVY() const { return vy; }
    float getV() const { return sqrt(vx * vx + vy * vy); }
    float getGravity() const { return gravity; }
    void setGravity(float g) { gravity = g; }
    float getRestitution() const { return restitution; }
    void setRestitution(float r) { restitution = r; }
    float getInitX() const { return initX; }
    float getInitY() const { return initY; }
    float getDisplacementX() const { return x - initX; }
    float getDisplacementY() const { return y - initY; }
    float getKineticEnergy() const { return 0.5f * (vx*vx + vy*vy); }  // m=1
    float getPotentialEnergy(float groundY) const {
        float h = groundY - y - radius;  // 离地高度
        if (h < 0) h = 0;
        return gravity * h;  // m=1, g=gravity
    }
    float getMechanicalEnergy(float groundY) const {
        return getKineticEnergy() + getPotentialEnergy(groundY);
    }
    void reset(float x, float y, float vx, float vy, float gravity, float restitution = 1.0f) {
        this->x = x; this->y = y;
        this->vx = vx; this->vy = vy;
        this->gravity = gravity;
        this->restitution = restitution;
        this->initX = x; this->initY = y;
    }
};