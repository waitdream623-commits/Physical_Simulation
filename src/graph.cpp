#include "graph.h"

Graph::Graph() {
    for (int i = 0; i < 300; ++i) {
        positionBuffer[i] = 0.0f;
        timeBuffer[i] = 0.0f;
    }
}

void Graph::DrawLineStrip(Rectangle area) {
    if (sampleCount < 2) return;

    // 找最大速度
    int startIdx = (writeIndex - sampleCount + 300) % 300;
    float maxSpeed = 0;
    for (int i = 0; i < sampleCount; ++i) {
        int idx = (startIdx + i) % 300;
        if (positionBuffer[idx] > maxSpeed) maxSpeed = positionBuffer[idx];
    }
    if (maxSpeed == 0) maxSpeed = 1;

    // 时间范围
    int lastIdx = (writeIndex - 1 + 300) % 300;
    float tStart = timeBuffer[startIdx];
    float tEnd   = timeBuffer[lastIdx];
    float tRange = tEnd - tStart;
    if (tRange <= 0) return;

    float gx = area.x, gy = area.y, gw = area.width, gh = area.height;

    // ── 背景边框 ──
    DrawRectangleLinesEx(area, 1, (Color){ 180, 180, 180, 255 });

    // ── 横向网格线 + Y 轴数值标签 ──
    for (int pct = 0; pct <= 4; ++pct) {
        float yLine = gy + gh * (1.0f - pct / 4.0f);
        float val = maxSpeed * pct / 4.0f;
        if (pct > 0 && pct < 4)
            DrawLine(gx, yLine, gx + gw, yLine, (Color){ 210, 210, 210, 255 });
        DrawText(TextFormat("%.1f", val), gx + 2, yLine - 6, 10, DARKGRAY);
    }

    // ── 纵向网格线 ──
    for (int seg = 1; seg <= 3; ++seg) {
        float xLine = gx + gw * seg / 4.0f;
        DrawLine(xLine, gy, xLine, gy + gh, (Color){ 210, 210, 210, 255 });
    }

    // ── X 轴时间标签 ──
    DrawText(TextFormat("%.1fs", tStart), gx + 2, gy + gh + 2, 10, DARKGRAY);
    DrawText(TextFormat("%.1fs", tEnd), gx + gw - 36, gy + gh + 2, 10, DARKGRAY);

    // ── 折线 ──
    Vector2 prev;
    for (int i = 0; i < sampleCount; ++i) {
        int idx = (startIdx + i) % 300;
        float x = gx + (timeBuffer[idx] - tStart) / tRange * gw;
        float y = gy + gh - (positionBuffer[idx] / maxSpeed) * gh;

        if (i > 0) DrawLineEx(prev, { x, y }, 2.0f, BLUE);
        prev = { x, y };
    }
}

void Graph::updatePositionBuffer(const Ball& ball) {
    positionBuffer[writeIndex] = ball.getV();
    timeBuffer[writeIndex]     = (float)GetTime();
    writeIndex = (writeIndex + 1) % 300;
    if (sampleCount < 300) sampleCount++;
}

void Graph::Clear() {
    writeIndex = 0;
    sampleCount = 0;
    for (int i = 0; i < 300; ++i) {
        positionBuffer[i] = 0.0f;
        timeBuffer[i] = 0.0f;
    }
}