/*******************************************************************************************
*
*   raylib example - Pong (2D Game)
*
*   Compile with:
*       gcc -o pong pong.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
*
********************************************************************************************/

#include "raylib.h"

#define PADDLE_WIDTH  10
#define PADDLE_HEIGHT 100
#define BALL_RADIUS   10

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib - Pong");

    // Game elements
    Rectangle player1 = { 30, screenHeight / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT };
    Rectangle player2 = { screenWidth - 40, screenHeight / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT };

    Vector2 ballPosition = { screenWidth / 2.0f, screenHeight / 2.0f };
    Vector2 ballSpeed = { 4.0f, 4.0f };

    int player1Score = 0;
    int player2Score = 0;

    SetTargetFPS(60);

    // Game loop
    while (!WindowShouldClose())
    {
        // Update
        //----------------------------------------------------------------------------------
        // Player controls
        if (IsKeyDown(KEY_W)) player1.y -= 5;
        if (IsKeyDown(KEY_S)) player1.y += 5;

        if (IsKeyDown(KEY_UP)) player2.y -= 5;
        if (IsKeyDown(KEY_DOWN)) player2.y += 5;

        // Ball movement
        ballPosition.x += ballSpeed.x;
        ballPosition.y += ballSpeed.y;

        // Bounce off top and bottom
        if (ballPosition.y <= 0 + BALL_RADIUS || ballPosition.y >= screenHeight - BALL_RADIUS)
        {
            ballSpeed.y *= -1;
        }

        // Bounce off paddles
        if (CheckCollisionCircleRec(ballPosition, BALL_RADIUS, player1))
        {
            ballSpeed.x *= -1;
            ballPosition.x = player1.x + player1.width + BALL_RADIUS;
        }

        if (CheckCollisionCircleRec(ballPosition, BALL_RADIUS, player2))
        {
            ballSpeed.x *= -1;
            ballPosition.x = player2.x - BALL_RADIUS;
        }

        // Score
        if (ballPosition.x < 0)
        {
            player2Score++;
            ballPosition = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
            ballSpeed = (Vector2){ 4.0f, 4.0f };
        }

        if (ballPosition.x > screenWidth)
        {
            player1Score++;
            ballPosition = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
            ballSpeed = (Vector2){ -4.0f, 4.0f };
        }

        // Keep paddles on screen
        if (player1.y < 0) player1.y = 0;
        if (player1.y + PADDLE_HEIGHT > screenHeight) player1.y = screenHeight - PADDLE_HEIGHT;

        if (player2.y < 0) player2.y = 0;
        if (player2.y + PADDLE_HEIGHT > screenHeight) player2.y = screenHeight - PADDLE_HEIGHT;
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(BLACK);

            DrawRectangleRec(player1, WHITE);
            DrawRectangleRec(player2, WHITE);
            DrawCircleV(ballPosition, BALL_RADIUS, RAYWHITE);

            DrawText(TextFormat("%d", player1Score), screenWidth / 4, 20, 40, WHITE);
            DrawText(TextFormat("%d", player2Score), 3 * screenWidth / 4, 20, 40, WHITE);

            DrawFPS(10, 10);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    CloseWindow();

    return 0;
}
