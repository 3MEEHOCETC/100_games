#include "raylib.h"
#include <vector>
#include "entities.h"


const int screenWidth = 800;
const int screenHeight = 450;
const int brickRows = 5;
const int brickCols = 10;
const float paddleSpeed = 8.0f;
const float ballSpeed = 6.0f;

struct Brick {
    Rectangle rect;
    bool active;
    };

int main() {
    InitWindow(screenWidth, screenHeight, "Maximilian's Breakout #001");
SetTargetFPS(60);
//Инициализация платформы
Rectangle paddle = { screenWidth/2.0f - 50, screenHeight - 40, 100, 15};

//Инициализация мяча
Vector2 ballPosition = {
    screenWidth/2.0f, screenHeight/2.0f};
    Vector2 ballSpeedVec = { ballSpeed, -ballSpeed};
    float ballRadius = 8.0f;

    //Инициализация кирпичей
    std::vector<Brick> bricks;
    float brickWidth = screenWidth / brickCols;
    float brickHeight = 20;

    for (int y = 0; y < brickRows; y++) {
        for (int x = 0; x < brickCols; x++) {
            bricks.push_back({{
                (float)x * brickWidth + 2, (float)y * brickHeight + 30, brickWidth - 4, brickHeight - 4}, true});

            }}

            bool gameOver = false; 

            while (!WindowShouldClose()) {
                if (!gameOver) {
                    //управление платформой (мышь -> тап)
                    paddle.x = GetMouseX() - paddle.width/2.0f;
                    if (paddle.x < 0) paddle.x = 0;
                    if (paddle.x > screenWidth - paddle.width) paddle.x = screenWidth - paddle.width;

                    //Движение мяча
                    ballPosition.x += ballSpeedVec.x;
                    ballPosition.y += ballSpeedVec.y;

                    //Отскок от стен
                    if (ballPosition.x + ballRadius >= screenWidth || ballPosition.x - ballRadius <= 0) ballSpeedVec.x *= -1;
                    if (ballPosition.y - ballRadius <= 0) ballSpeedVec.y *= -1;
                    if (ballPosition.y + ballRadius >= screenHeight) gameOver = true; // геймовер

                    // отскок от платформы
                    if (CheckCollisionCircleRec(ballPosition, ballRadius, paddle)) {
                        if (ballSpeedVec.y > 0) {
                            ballSpeedVec.y *= -1;
                            ballSpeedVec.x = (ballPosition.x - (paddle.x + paddle.width/2.0f)) / (paddle.width/2.0f) * ballSpeed;

                        }
                    }

                    //столкновение с кирпичами
                    for (auto& brick : bricks) {
                        if (brick.active && CheckCollisionCircleRec(ballPosition, ballRadius, brick.rect)) {
                            brick.active = false;
                            ballSpeedVec.y *= -1;
                            break;
                        }
                    }
                }

                BeginDrawing();
                ClearBackground(RAYWHITE);

                if (!gameOver) {
                    DrawRectangleRec(paddle, BLACK);
                    DrawCircleV(ballPosition, ballRadius, MAROON);

                    for (const auto& brick : bricks) {
                        if (brick.active) DrawRectangleRec(brick.rect, BLUE);
                    }
                    } else {
                        DrawText("GAME OVER", screenWidth/2.0f - 100, screenHeight/2.0f - 20, 40, DARKGRAY);
                        DrawText("Press MOUSE to RESTART", screenWidth/2.0f - 120, screenHeight/2.0f + 30, 20, DARKGRAY);
                        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                            gameOver = false;
                            ballPosition = { screenWidth/2.0f, screenHeight/2.0f };
                            ballSpeedVec = { ballSpeed, -ballSpeed };
                            for (auto& brick : bricks) brick.active = true;
                        }
                    }
                    EndDrawing();
                            }
        CloseWindow();
        return 0;
                        }
