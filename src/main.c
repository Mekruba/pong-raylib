#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>
// PLAN
//
// Ball - should be a rectangle with positions x,y, size w,h where w=h, and
// velocity in x,y direction. velocity changes in both x and y when git by puck
// and only y when hit by wall
//
// Puck - A rectangle with pos x,y and size w,h. Reflects ball when they
// intersect.
//
// Player - player has score and a puck. Player can move the puck up and down
// based on keyboard input
//
// Score- A score is shown as text on each side showing points for each player
//
// Gamestate - several gamestates/programstates exist to show if we are in main
// menu, playing game, pausing or finished game
//
// Draw loop - the draw loop renders the frame based on the gamestate
//
// Inputpolling - each frame we poll for inputs and act on them before drawing
// the frame.
//

#define PUCKSPEED 4u

bool startRound = false;

typedef enum {
  TITLE_SCREEN,
  WAITING_FOR_SERVE,
  BALL_IN_PLAY,
  PAUSED
} GameState;

typedef struct {
  Rectangle r;
  int velocityX;
  int velocityY;
} Ball;

typedef struct {
  int score;
  Rectangle puck;
} Player;

void HandleWallCollision(Ball *b) {
  int screenY = GetScreenHeight();

  if (b->r.y <= 0 || b->r.y + b->r.height >= screenY) {
    b->velocityY *= -1;
  }
}

void HandlePuckCollision(Ball *b, Player *p) {
  if (CheckCollisionRecs(b->r, p->puck)) {
    b->velocityX *= -1;
  }
}

// Update the function signature to return the new game state
GameState HandleScoreCollision(Ball *b, const Rectangle *b1,
                               const Rectangle *b2, Player *p1, Player *p2) {
  // Check if ball collides with bound boxes
  // Player 2 score
  if (CheckCollisionRecs(b->r, *b1)) {
    b->r.x = 400 - 5;
    b->r.y = 225 - 5;
    b->velocityX *= -1;
    b->velocityY *= -1;
    p2->score += 1;
    return WAITING_FOR_SERVE; // Return new state
  }
  // Player 1 score
  else if (CheckCollisionRecs(b->r, *b2)) {
    b->r.x = 400 - 5;
    b->r.y = 225 - 5;
    b->velocityX *= -1;
    b->velocityY *= -1;
    p1->score += 1;
    return WAITING_FOR_SERVE; // Return new state
  }

  return BALL_IN_PLAY; // No score, keep playing
}

void CPUAct(Ball *b, Player *p2) {
  if (b->r.y + b->r.height / 2 > p2->puck.y + p2->puck.height / 2) {
    p2->puck.y += PUCKSPEED;
  }
  if (b->r.y + b->r.height / 2 < p2->puck.y + p2->puck.height / 2) {
    p2->puck.y -= PUCKSPEED;
  }
}


int main(void) {
  InitWindow(800, 450, "pong-raylib");
  SetTargetFPS(60);

  // CONSTANTS
  const int SCORE_REC_HEIGHT = GetScreenHeight();
  const int SCORE_REC_WIDTH = 10;

  // Score bound boxes
  const Rectangle boundBoxP1 = {0, 0, SCORE_REC_WIDTH, SCORE_REC_HEIGHT};
  const Rectangle boundBoxP2 = {GetScreenWidth() - SCORE_REC_WIDTH, 0,
                                SCORE_REC_WIDTH, SCORE_REC_HEIGHT};

  GameState gameState = TITLE_SCREEN;

  Rectangle puck = {50, 50, 50, 100};
  Ball ball = {
      .r =
          {
              .x = 400 - 5,
              .y = 225 - 5,
              .width = 20,
              .height = 20,
          },
      .velocityX = -4,
      .velocityY = -4,
  };
  Player player1 = {
      .puck =
          {
              .x = 50,
              .y = 50,
              .width = 30,
              .height = 100,
          },
      .score = 0,
  };
  Player player2 = {
      .puck =
          {
              .x = GetScreenWidth() - 80,
              .y = 50,
              .width = 30,
              .height = 100,
          },
      .score = 0,
  };

  int vel = 3;

  while (!WindowShouldClose()) {

    switch (gameState) {

    case TITLE_SCREEN:
      if (IsKeyPressed(KEY_ENTER)) {
        gameState = WAITING_FOR_SERVE;
      }
      break;

    case WAITING_FOR_SERVE:
      if (IsKeyPressed(KEY_SPACE)) {
        gameState = BALL_IN_PLAY;
      }
      break;

    case BALL_IN_PLAY:
      // Move ball
      ball.r.x += ball.velocityX;
      ball.r.y += ball.velocityY;

      // Move pucks
      if (IsKeyDown(KEY_W)) {
        player1.puck.y -= PUCKSPEED;
      }
      if (IsKeyDown(KEY_S)) {
        player1.puck.y += PUCKSPEED;
      }

      if (IsKeyDown(KEY_UP)) {
        player2.puck.y -= PUCKSPEED;
      }
      if (IsKeyDown(KEY_DOWN)) {
        player2.puck.y += PUCKSPEED;
      }

      HandleWallCollision(&ball);
      HandlePuckCollision(&ball, &player1);
      HandlePuckCollision(&ball, &player2);
      CPUAct(&ball, &player2);
      gameState = HandleScoreCollision(&ball, &boundBoxP1, &boundBoxP2,
                                       &player1, &player2);

      break;

    case PAUSED:
      if (IsKeyPressed(KEY_P)) {
        gameState = BALL_IN_PLAY;
      }
      break;
    }

    // -------- DRAWING --------
    BeginDrawing();
    ClearBackground(BLACK);

    switch (gameState) {

    case TITLE_SCREEN:
      DrawText("PONG", 330, 150, 60, WHITE);
      DrawText("Press ENTER to Start", 250, 250, 30, GRAY);
      break;

    default:
      DrawRectangleRec(ball.r, RED);
      DrawRectangleRec(player1.puck, WHITE);
      DrawRectangleRec(player2.puck, WHITE);

      DrawText(TextFormat("%d", player1.score), 150, 150, 40, WHITE);
      DrawText(TextFormat("%d", player2.score), 650, 150, 40, WHITE);
      break;
    }

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
