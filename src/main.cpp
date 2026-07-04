#include <raylib.h>
#include <string.h>
#include <stdlib.h>
#include "ball.h"
#include "graph.h"

// ── 场景配置 ──
struct SceneConfig {
    const char* name;
    const char* question;
    float x, y;
    float vx, vy;
    float gravity;
    float restitution;
};

static const SceneConfig scenes[] = {
    { "Free Fall",        "",                          400, 50,  0.0f,  0.0f, 0.5f, 1.0f },
    { "Vertical Throw",   "",                          400, 300, 0.0f, -8.0f, 0.5f, 1.0f },
    { "Horizontal Throw", "",                          100, 100, 5.0f,  0.0f, 0.5f, 1.0f },
    { "Oblique Throw",    "",                          100, 100, 4.0f, -5.0f, 0.5f, 1.0f },
    { "Inelastic Bounce", "",                          400, 50,  3.0f,  0.0f, 0.5f, 0.7f },
    { "Q1: Free Fall",    "Q1: 80m free fall (g=5)",   400, 30,  0.0f,  0.0f, 5.0f, 1.0f },
    { "Q2: Upward",       "Q2: Upward 12m/s (g=6)",    400, 550, 0.0f, -12.0f, 6.0f, 1.0f },
    { "Q3: Horizontal",   "Q3: 6m/s from 45m (g=5)",  50, 10,  6.0f,  0.0f, 5.0f, 1.0f },
};

static const int sceneCount = sizeof(scenes) / sizeof(scenes[0]);
static int currentScene = 0;
static bool paused = false;

// ── 输入系统 ──
static char inputBuffer[128] = "";
static int inputLen = 0;
static bool inputMode = false;

// 从输入文本提取参数，配置小球
static void applyInput(const char* text, Ball& ball, Graph& graph) {
    float h = -1, vx = -999, vy = -999, g = -1;
    float v0 = -1, angle = -1;

    // 解析每个关键字
    const char* p;
    if ((p = strstr(text, "h=")))  h  = (float)atof(p + 2);
    if ((p = strstr(text, "v0="))) v0 = (float)atof(p + 3);
    if ((p = strstr(text, "vx="))) vx = (float)atof(p + 3);
    if ((p = strstr(text, "vy="))) vy = (float)atof(p + 3);
    if ((p = strstr(text, "g=")))  g  = (float)atof(p + 2);
    if ((p = strstr(text, "angle="))) angle = (float)atof(p + 6);

    // 计算最终参数
    float px = 400, py = 100, pvx = 0, pvy = 0, pg = 0.5f;

    if (h >= 0) py = 590 - h;       // h=80 → y=510（屏幕坐标反向）
    if (vx > -998) pvx = vx;       // 水平速度
    if (vy > -998) pvy = -vy;      // vy 正数向上 → 屏幕坐标取反
    if (g >= 0)    pg = g;

    // 角度模式：angle + v0
    if (angle >= 0 && v0 > 0) {
        float rad = angle * DEG2RAD;
        pvx = v0 * cosf(rad);
        pvy = -v0 * sinf(rad);     // 向上为负
    } else if (v0 > 0 && vy <= -998) {
        pvy = -v0;                 // v0 单独 = 竖直上抛
    }

    ball.reset(px, py, pvx, pvy, pg, 1.0f);
    graph.Clear();
}

int main()
{
    InitWindow(800, 600, "Ball Physics Simulator");
    SetTargetFPS(60);

    const SceneConfig& cfg = scenes[currentScene];
    Ball ball(cfg.x, cfg.y, 10, cfg.vx, cfg.vy, cfg.gravity);
    Graph graph;

    Rectangle gameArea  = { 2, 2, 596, 596 };
    Rectangle panelArea = { 600, 0, 200, 600 };
    Rectangle graphArea = { 615, 290, 175, 280 };

    while (!WindowShouldClose())
    {
        // ── 输入模式处理 ──
        if (inputMode) {
            int c = GetCharPressed();
            while (c > 0) {
                if (c >= 32 && c <= 126 && inputLen < 126) {
                    inputBuffer[inputLen++] = (char)c;
                    inputBuffer[inputLen] = '\0';
                }
                c = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && inputLen > 0) {
                inputBuffer[--inputLen] = '\0';
            }
            if (IsKeyPressed(KEY_ENTER)) {
                applyInput(inputBuffer, ball, graph);
                inputMode = false;
                inputBuffer[0] = '\0';
                inputLen = 0;
            }
            if (IsKeyPressed(KEY_ESCAPE)) {
                inputMode = false;
                inputBuffer[0] = '\0';
                inputLen = 0;
            }
        } else {
            int key = GetKeyPressed();
            if (key == KEY_I) {
                inputMode = true;
                inputBuffer[0] = '\0';
                inputLen = 0;
            }
        }

        // ── 其他键盘（非输入模式） ──
        if (!inputMode) {
            int key = GetKeyPressed();
            if (key >= KEY_ONE && key <= KEY_EIGHT) {
                int idx = key - KEY_ONE;
                if (idx < sceneCount) {
                    currentScene = idx;
                    const SceneConfig& s = scenes[currentScene];
                    ball.reset(s.x, s.y, s.vx, s.vy, s.gravity, s.restitution);
                    graph.Clear();
                }
            }
            if (IsKeyPressed(KEY_R)) {
                const SceneConfig& s = scenes[currentScene];
                ball.reset(s.x, s.y, s.vx, s.vy, s.gravity, s.restitution);
                graph.Clear();
            }
            if (IsKeyPressed(KEY_LEFT))  ball.reset(ball.getPosition().x, ball.getPosition().y, ball.getVX()-0.5f, ball.getVY(), ball.getGravity(), ball.getRestitution());
            if (IsKeyPressed(KEY_RIGHT)) ball.reset(ball.getPosition().x, ball.getPosition().y, ball.getVX()+0.5f, ball.getVY(), ball.getGravity(), ball.getRestitution());
            if (IsKeyPressed(KEY_UP))    ball.reset(ball.getPosition().x, ball.getPosition().y, ball.getVX(), ball.getVY()-0.5f, ball.getGravity(), ball.getRestitution());
            if (IsKeyPressed(KEY_DOWN))  ball.reset(ball.getPosition().x, ball.getPosition().y, ball.getVX(), ball.getVY()+0.5f, ball.getGravity(), ball.getRestitution());
            if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))      ball.setGravity(ball.getGravity()+0.1f);
            if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT)) ball.setGravity(fmaxf(ball.getGravity()-0.1f,0));
            if (IsKeyPressed(KEY_SPACE)) paused = !paused;
        }

        // ── 更新 ──
        if (!paused) { ball.update(); graph.updatePositionBuffer(ball); }

        // ── 绘制 ──
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangleLinesEx(gameArea, 2, DARKGRAY);
        DrawRectangleRec(panelArea, LIGHTGRAY);

        DrawText(scenes[currentScene].name, 10, 10, 20, DARKGRAY);
        const char* q = scenes[currentScene].question;
        if (q[0]) DrawText(q, 10, 40, 16, BLACK);

        DrawText("1-8 Scene | R Reset | I Input | Space Pause", 10, 575, 14, GRAY);
        DrawText("Arrows:v  +/-:g", 10, 555, 14, GRAY);

        if (paused) {
            DrawRectangle(0, 0, 600, 600, (Color){255,255,255,120});
            DrawText("== PAUSED ==", 200, 280, 40, RED);
        }

        // ── 输入框 ──
        if (inputMode) {
            DrawRectangle(10, 80, 580, 30, (Color){240,240,240,255});
            DrawRectangleLines(10, 80, 580, 30, DARKGRAY);
            DrawText(inputBuffer, 15, 85, 20, BLACK);
            // 光标闪烁
            if ((int)(GetTime()*2)%2 == 0)
                DrawText("_", 15 + MeasureText(inputBuffer,20), 85, 20, BLACK);
            DrawText("h= v0= vx= vy= g= angle=", 15, 115, 14, GRAY);
            DrawText("Enter=Apply  Esc=Cancel", 15, 132, 14, GRAY);
        }

        // ── Panel ──
        float gnd = GetScreenHeight();
        int xp=605, yp=10, ls=18;
        DrawText("=== Data ===", xp, yp, 16, DARKGRAY); yp+=22;
        DrawText(TextFormat("Time: %.2f s",GetTime()), xp, yp, 14, BLACK); yp+=ls;
        DrawText(TextFormat("v = %.2f",ball.getV()), xp, yp, 14, BLUE); yp+=ls;
        DrawText(TextFormat("vx= %.2f",ball.getVX()), xp, yp, 14, BLUE); yp+=ls;
        DrawText(TextFormat("vy= %.2f",ball.getVY()), xp, yp, 14, BLUE); yp+=ls+4;
        DrawText("--- Energy ---", xp, yp, 14, DARKGRAY); yp+=ls;
        DrawText(TextFormat("Ek= %.2f",ball.getKineticEnergy()), xp, yp, 14, ORANGE); yp+=ls;
        DrawText(TextFormat("Ep= %.2f",ball.getPotentialEnergy(gnd)), xp, yp, 14, GREEN); yp+=ls;
        DrawText(TextFormat("E = %.2f",ball.getMechanicalEnergy(gnd)), xp, yp, 14, RED); yp+=ls+4;
        DrawText("--- Config ---", xp, yp, 14, DARKGRAY); yp+=ls;
        DrawText(TextFormat("g = %.2f",ball.getGravity()), xp, yp, 14, BLACK); yp+=ls;
        DrawText(TextFormat("e = %.2f",ball.getRestitution()), xp, yp, 14, BLACK); yp+=ls+4;
        DrawText("--- Motion ---", xp, yp, 14, DARKGRAY); yp+=ls;
        DrawText(TextFormat("dx= %.1f",ball.getDisplacementX()), xp, yp, 14, BLACK); yp+=ls;
        DrawText(TextFormat("dy= %.1f",ball.getDisplacementY()), xp, yp, 14, BLACK); yp+=ls;
        DrawText("v-t Graph", 660, 272, 14, DARKGRAY);

        ball.draw();
        graph.DrawLineStrip(graphArea);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}