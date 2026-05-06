#include "raylib.h"
#include <vector>

struct Brick {
    Rectangle rect;
    bool active;

};

class Paddle {
    public:
    Rectangle rect;
    Color color;

    Paddle(float x, float y, float w, float h, Color c) {
        rect = { x, y, w, h };
        color = c;
    }
    void Update() {
        rect.x = GetMouseX() - rect.width / 2.0f;
        //ограничение движения экраном
        if (rect.x < 0) rect.x = 0;
        if (rect.x > GetScreenWidth() - rect.width) rect.x = GetScreenWidth() - rect.width;

    }
    void Draw() {
        DrawRectangleRec(rect, color);
    }
};

class Ball {
    public:
    Vector2 position;
    Vector2 speed;
    float radius;
    Color color;

    Ball(Vector2 pos, Vector2 spd, float r, Color c)
    : position(pos), speed(spd), radius(r), color(c) {}

    void Update() {
        position.x += speed.x;
        position.y += speed.y;

        //отскок от боковых стен
        if (position.x + radius >= GetScreenWidth() || position.x - radius <= 0) speed.x *= -1;
        //отскок от потолка
        if (position.y - radius <= 0) speed.y *= -1;
            }

            void Draw() {
                DrawCircleV(position, radius, color);

            }
            void SpeedUp() {
                float maxSpeed = 12.0f; //жесткий лимит скорости

                //ускоряем если текущая скорость меньше лимита
                if (speed.x < maxSpeed && speed.x > -maxSpeed) speed.x *= 1.1f; // ускорение на 10%
                if (speed.y < maxSpeed && speed.y > -maxSpeed) speed.y *= 1.1f;
            }
};

class BrickManager {
    public:
    std::vector<Brick> bricks;

    BrickManager(int rows, int cols, float screenWidth) {
        float brickWidth = screenWidth / cols;
        float brickHeight = 20;

        for (int y = 0; y < rows; y++) {
            for (int x = 0; x < cols; x++) {
                bricks.push_back({{ (float)x * brickWidth + 2, (float)y * brickHeight + 30, brickWidth - 4, brickHeight - 4 }, true});

            }
        }
        }

        void Draw() {
            for (const auto& brick : bricks) {
                if (brick.active) DrawRectangleRec(brick.rect, BLUE);
            }
        }
        void Reset() {
            for (auto& brick : bricks) brick.active = true;
        }
};