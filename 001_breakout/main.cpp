#include "raylib.h"
#include <vector>
#include "entities.h"


const int screenWidth = 800;
const int screenHeight = 450;
const int brickRows = 5;
const int brickCols = 10;
const float paddleSpeed = 8.0f;
const float ballSpeed = 6.0f;



int main() {
    InitWindow(screenWidth, screenHeight, "Maximilian's Breakout #001");
SetTargetFPS(60);
//Инициализация платформы
Paddle player(screenWidth/2.0f - 50, screenHeight - 40, 100, 15, BLACK);
Ball ball({ screenWidth/2.0f, screenHeight/2.0f} , { ballSpeed, -ballSpeed }, 8.0f, MAROON);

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
                    // вызываем методы объектов которые мы написали в entities.h
                    player.Update();
                    ball.Update();

                    //оставляем в main только взаимодействие между объектами
                    if (CheckCollisionCircleRec(ball.position, ball.radius, player.rect)) {
                        ball.speed.y *= -1;
                    }

                    //взаимодействие с кирпичами (если используешь BrickManager)
                    for (auto& brick : bricks.bricks) {
                        if (brick.active && CheckCollisionCircleRec(ball.position, ball.radius, brick.rect)) {
                            brick.active = false;
                            ball.speed.y *= -1;
                                            }
                    }

                    if (ballPosition.y + ballRadius >= screenHeight) gameOver = true; // геймовер
                }
                    

                    

                BeginDrawing();
                ClearBackground(RAYWHITE);

                player.Draw();
                ball.Draw();
                bricks.Draw();

                
                    EndDrawing();
                            }
        CloseWindow();
        return 0;
                        }
