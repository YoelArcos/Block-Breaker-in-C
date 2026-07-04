#include <stdio.h>
#include "raylib.h"
#include <stdlib.h>

// Game
#define ISPLAYING 1

// Block
#define BLOCKWIDTH 110
#define BLOCKHEIGHT 40

// Ball
#define BALL_RADIUS 20

// Screen
#define SCREENWIDTH 900
#define SCREENHEIGHT 500

// Translation
#define CENTER_X_BLOCK ((SCREENWIDTH - BLOCKWIDTH) / 2)
#define CENTER_X ((SCREENWIDTH) / 2)
#define CENTER_Y ((SCREENHEIGHT) / 2)
#define TOP_Y 0
#define BOTTOM_Y SCREENHEIGHT - BLOCKHEIGHT

// Pattern
#define PATTERNROW 3
#define PATTERNCOLUMNS 8

// Random
#define MIN 0
#define MAX 255
#define RANDOM_NUM (rand() % (MAX - MIN + 1)) + MIN

struct player_block
{
    float x;
    float y;
};

struct ball_circle
{
    float x;
    float y;
};

// Draws enemies based on the given Pattern with their own collision detection.
int DrawEnemies(int pattern[PATTERNROW][PATTERNCOLUMNS], float *ballX, float *ballY, float *ballVelY, Color enemyColors[PATTERNROW][PATTERNCOLUMNS])
{
    int nextYPos = 0;

    for (int i = 0; i < PATTERNROW; i++)
    {
        int nextXPos = 0;

        for (int j = 0; j < PATTERNCOLUMNS; j++)
        {
            if (pattern[i][j] == 1)
            {
                // create an enemy instance.

                int enemyX = j * (BLOCKWIDTH + 5);
                int enemyY = i * (BLOCKHEIGHT + 5);

                Rectangle enemyRect = {
                    enemyX,
                    enemyY,
                    BLOCKWIDTH,
                    BLOCKHEIGHT};

                DrawRectangle(enemyRect.x, enemyRect.y, BLOCKWIDTH, BLOCKHEIGHT, enemyColors[i][j]);

                if (CheckCollisionCircleRec((Vector2){*ballX, *ballY}, BALL_RADIUS, enemyRect))
                {
                    pattern[i][j] = 0;
                    *ballVelY = *ballVelY * -1;
                }

                // DrawRectangle(nextXPos, nextYPos, BLOCKWIDTH, BLOCKHEIGHT, RED);
                nextXPos += BLOCKWIDTH + 5;
            }
            else
            {
                nextXPos += BLOCKWIDTH + 5;
            }
        }

        nextYPos += 45;
    }

    return 0;
}

// Moves playerblock based on given keyboard input (A or D) left/right.
int MovePlayer(float currentX)
{
    if (IsKeyDown(KEY_D))
    {
        // Move player right.
        if (currentX < (SCREENWIDTH) && currentX >= 0)
        {
            currentX += 15;
        }
    }

    if (IsKeyDown(KEY_A))
    {
        // Move player left.
        if (currentX <= SCREENWIDTH && currentX >= 0)
        {
            currentX -= 15;
        }
    }

    // Clamp to screen boundaries
    if (currentX < 0)
    {
        currentX = 0;
    }

    if (currentX > SCREENWIDTH - BLOCKWIDTH)
    {
        currentX = SCREENWIDTH - BLOCKWIDTH;
    }

    return currentX;
}

// Handles the physics of the ball, by also checking the collision between objects.
int MoveBall(float *ballX, float *ballY, float playerX, float playerY, float *ballVelX, float *ballVelY, int *isPlaying)
{

    *ballX += *ballVelX;
    *ballY += *ballVelY;

    // TODO: change the collision logic to be more realistic. 02.07.2026 16:05
    if (CheckCollisionCircleRec((Vector2){*ballX, *ballY}, BALL_RADIUS, (Rectangle){playerX, playerY, BLOCKWIDTH, BLOCKHEIGHT}))
    {
        // If collision: change values of both x, and y, coords.
        float hitDistanceFromOriginXCoord = *ballX - playerX;

        float bounceSpeedY = -5.0F;

        if (hitDistanceFromOriginXCoord < BLOCKWIDTH / 4.0f)
        {
            *ballVelX = -5.0f;
            *ballVelY = bounceSpeedY;
            return 1;
        }

        if (hitDistanceFromOriginXCoord < BLOCKWIDTH / 2.0f)
        {
            *ballVelX = -2.5f;
            *ballVelY = bounceSpeedY;
            return 1;
        }

        if (hitDistanceFromOriginXCoord < BLOCKWIDTH * 3.0f / 4.0f)
        {
            *ballVelX = 2.5f;
            *ballVelY = bounceSpeedY;
            return 1;
        }

        if (hitDistanceFromOriginXCoord > BLOCKWIDTH * 3.0f / 4.0f)
        {
            *ballVelX = 5.0f;
            *ballVelY = bounceSpeedY;
            return 1;
        }

        //*ballVelY = *ballVelY * -1;
    }

    // Clamp Ball to boundaries.
    if (*ballX >= SCREENWIDTH - BALL_RADIUS || *ballX <= 0 + BALL_RADIUS)
    {
        *ballVelX = *ballVelX * -1;
    }

    if (*ballY <= 0 + BALL_RADIUS)
    {
        *ballVelY = *ballVelY * -1;
    }

    if (*ballY >= SCREENHEIGHT - BALL_RADIUS)
    {
        *ballVelY = *ballVelY * -1;

        // Loses game Message.
        printf("You have lost.\n");
        printf("Your score: "); // Show score, how many boxes got hit by the player.
        *isPlaying = 0;
    }
}

// Game Loop.
int main(void)
{
    float ballVelX = 0;
    float ballVelY = 3;

    int isPlaying = 1;

    struct player_block player = {CENTER_X_BLOCK, BOTTOM_Y};
    struct ball_circle ball = {CENTER_X, CENTER_Y};

    SetTargetFPS(60);
    InitWindow(SCREENWIDTH, SCREENHEIGHT, "Block Breaker 2D");

    // TODO: Make itself random.
    int blockPattern[3][8] =
        {
            {1, 1, 1, 1, 1, 1, 1, 1},
            {1, 1, 1, 1, 1, 1, 1, 1},
            {1, 1, 1, 1, 1, 1, 1, 1}};

    Color enemyColors[PATTERNROW][PATTERNCOLUMNS];

    for (int i = 0; i < PATTERNROW; i++)
    {
        for (int j = 0; j < PATTERNCOLUMNS; j++)
        {
            if (blockPattern[i][j] == 1)
            {
                enemyColors[i][j] = (Color){
                    GetRandomValue(0, 255),
                    GetRandomValue(0, 255),
                    GetRandomValue(0, 255),
                    255};
            }
            else
            {
                enemyColors[i][j] = BLANK;
            }
        }
    }

    while (!WindowShouldClose() && isPlaying)
    {

        BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawEnemies(blockPattern, &ball.x, &ball.y, &ballVelY, enemyColors);

        player.x = MovePlayer(player.x);
        DrawRectangle(player.x, player.y, BLOCKWIDTH, BLOCKHEIGHT, BLUE);

        MoveBall(&ball.x, &ball.y, player.x, player.y, &ballVelX, &ballVelY, &isPlaying);
        DrawCircle(ball.x, ball.y, BALL_RADIUS, GREEN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
