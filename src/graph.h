#pragma once
#include "ball.h"

class Graph {
public:
    Graph();
    void updatePositionBuffer(const Ball& ball);
    void DrawLineStrip(Rectangle area);
    void Clear();
private:
    float positionBuffer[300];
    float timeBuffer[300];
    int writeIndex = 0;   // 环形缓冲区写入位置
    int sampleCount = 0;  // 当前有效数据个数（最多 300）
};