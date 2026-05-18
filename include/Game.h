#pragma once
#include "Board.h"
#include "Pieces.h"
#include "IO.h"

static constexpr int INITIAL_WAIT_TIME = 700;
static constexpr int MIN_WAIT_TIME     = 80;
static constexpr int LINES_PER_LEVEL   = 10;

// Board geometry
static constexpr int BOARD_LEFT_PIX  = BOARD_POSITION - (BLOCK_SIZE * BOARD_WIDTH / 2);
static constexpr int BOARD_RIGHT_PIX = BOARD_POSITION + (BLOCK_SIZE * BOARD_WIDTH / 2);
static constexpr int BOARD_TOP_PIX   = SCREEN_HEIGHT  - (BLOCK_SIZE * BOARD_HEIGHT);

// UI panel — sits to the right of the board
static constexpr int UI_PANEL_X = BOARD_RIGHT_PIX + 20;
static constexpr int UI_PANEL_W = 100;

// Vertical layout — stacked down from top of board
static constexpr int NEXT_PANEL_Y = BOARD_TOP_PIX;
static constexpr int BEST_Y       = NEXT_PANEL_Y + 24 + (4 * BLOCK_SIZE + 10) + 15;
static constexpr int SCORE_Y      = BEST_Y  + 70;
static constexpr int LEVEL_Y      = SCORE_Y + 70;
static constexpr int LINES_Y      = LEVEL_Y + 70;
static constexpr int CONTROLS_Y   = LINES_Y + 60;

// Pause/game over overlay — centered in board
static constexpr int BOARD_CENTER_X = BOARD_POSITION;
static constexpr int PAUSE_TEXT_Y   = BOARD_TOP_PIX + (BLOCK_SIZE * BOARD_HEIGHT / 2) - 30;

class Game {
public:
    Game(Board* board, Pieces* pieces, IO* io);

    void DrawScene();
    void CreateNewPiece();
    int  AddLinesCleared(int lines);
    int  GetWaitTime() const;
    int  GetHighScore() const;
    void SaveHighScore() const;
    void LoadHighScore();

    int mPosX, mPosY;
    int mPiece, mRotation;
    int mScore;
    int mLevel;
    int mTotalLines;

private:
    int     mHighScore;
    int     mNextPiece, mNextRotation;
    Board*  mBoard;
    Pieces* mPieces;
    IO*     mIO;

    int  GetRand(int a, int b);
    void InitGame();
    void DrawPiece     (int x, int y, int piece, int rotation, bool ghost = false);
    void DrawGhostPiece();
    void DrawBoard     ();
    void DrawUI        ();
    void DrawNextPiece ();
};