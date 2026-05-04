#include "raylib.h"
#include <vector>
#include "entities.h"


const int screenWidth = 800;
const int screenHeight = 450;
const int brickRows = 5;
const int brickCols = 10;
const float paddleSpeed = 8.0f;
const float ballSpeed = 6.0f;

void ResetGame(Paddle& player, Ball& ball, BrickManager& bricks, int& score, bool& gameOver, int screenWidth, int screenHeight) {
   // возвращаем ракетку в центр
   player.rect.x = screenWidth / 2.0f - player.rect.width / 2.0f;
   // возвращаем мяч в центр и сбрасываем скорость
   ball.position = { screenWidth / 2.0f, screenHeight / 2.0f};
   ball.speed = { 6.0f, -6.0f }; // начальная скорость без ускорения

   // оживляем кирпичи
   bricks.Reset();

   // сбрасываем игровые показатели
   score = 0;
   gameOver = false;
}

int main() {
    InitWindow(screenWidth, screenHeight, "Maximilian's Breakout #001");
SetTargetFPS(60);
//Инициализация платформы
Paddle player(screenWidth/2.0f - 50, screenHeight - 40, 100, 15, BLACK);
Ball ball({ screenWidth/2.0f, screenHeight/2.0f} , { ballSpeed, -ballSpeed }, 8.0f, MAROON);

    //Инициализация кирпичей
    BrickManager bricks(brickRows, brickCols, (float)screenWidth);
   

            bool gameOver = false; 
int score = 0;
int bricksLeft = brickRows * brickCols; // для условия победы

            while (!WindowShouldClose()) {
                //проверка кнопки рестарта в любой момент
                if (IsKeyPressed(KEY_R)) {
                    ResetGame(player, ball, bricks, score, gameOver, screenWidth, screenHeight);
                }
                if (!gameOver) {
                    // вызываем методы объектов которые мы написали в entities.h
                    player.Update();
                    ball.Update();

                    //оставляем в main только взаимодействие между объектами
                    if (CheckCollisionCircleRec(ball.position, ball.radius, player.rect)) {
                        if (ball.speed.y > 0) { //проверка что шар летит вниз
                           ball.speed.y *= -1;
                        //выталкиваем шар чтобы не застрял
                        ball.position.y = player.rect.y - ball.radius - 1.0f;
                    ball.SpeedUp(); // ускоряем при каждом ударе 
                    } 
                    }

                    //взаимодействие с кирпичами (если используешь BrickManager)
                    for (auto& brick : bricks.bricks) {
                        if (brick.active && CheckCollisionCircleRec(ball.position, ball.radius, brick.rect)) {
                            brick.active = false;
                            ball.speed.y *= -1;
                            score += 10; //+10 points
                            bricksLeft--; //уменьшаем счетчик кирпичей
                            ball.SpeedUp(); // ускоряем шар
                                            }
                    }
//условие победы
if (bricksLeft <= 0) {
    gameOver = true;
}
                    if (ball.position.y + ball.radius >= screenHeight) gameOver = true; // геймовер
                }
                    

                    

                BeginDrawing();
                ClearBackground(RAYWHITE);
DrawText(TextFormat("SCORE: %i", score), 10, 10, 20, DARKGRAY);

if (bricksLeft <= 0) {
    DrawText("YOU WIN!", screenWidth/2 - 80, screenHeight/2, 40, GREEN);
}
                player.Draw();
                ball.Draw();
                bricks.Draw();
if (gameOver) {
    DrawText("GAME OVER! press 'R' to Restart", screenWidth/2 - 150, screenHeight/2 + 40, 20, DARKGRAY);

}
DrawText("Press 'R' to 'Reset", 10, screenHeight - 30, 20, LIGHTGRAY);
                
                    EndDrawing();
                            }
        CloseWindow();
        return 0;
                        }
