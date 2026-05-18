#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <string>

static const Color PIECE_COLORS[7] = {
    YELLOW,   // 0: O
    CYAN,     // 1: I
    ORANGE,   // 2: L
    BLUE,     // 3: J
    GREEN,    // 4: S
    RED,      // 5: Z
    MAGENTA,  // 6: T
};

Game::Game(Board* board, Pieces* pieces, IO* io)
    : mPosX(0), mPosY(0), mPiece(0), mRotation(0),
      mScore(0), mLevel(1), mTotalLines(0),
      mHighScore(0),
      mNextPiece(0), mNextRotation(0),
      mBoard(board), mPieces(pieces), mIO(io)
{
    LoadHighScore();
    InitGame();
}

int Game::GetRand(int a, int b) {
    return rand() % (b - a + 1) + a;
}

int Game::GetWaitTime() const {
    int wait = INITIAL_WAIT_TIME - (mLevel - 1) * 60;
    return (wait < MIN_WAIT_TIME) ? MIN_WAIT_TIME : wait;
}

void Game::LoadHighScore() {
    FILE* f = fopen("highscore.dat", "r");
    if (f) { fscanf(f, "%d", &mHighScore); fclose(f); }
}

void Game::SaveHighScore() const {
    if (mScore > mHighScore) {
        FILE* f = fopen("highscore.dat", "w");
        if (f) { fprintf(f, "%d", mScore); fclose(f); }
    }
}

int Game::GetHighScore() const {
    return (mScore > mHighScore) ? mScore : mHighScore;
}

void Game::InitGame() {
    srand((unsigned int)time(nullptr));

    mPiece    = GetRand(0, 6);
    mRotation = GetRand(0, 3);
    mPosX     = (BOARD_WIDTH / 2) + mPieces->GetXInitialPosition(mPiece, mRotation);
    mPosY     = mPieces->GetYInitialPosition(mPiece, mRotation);

    mNextPiece    = GetRand(0, 6);
    mNextRotation = GetRand(0, 3);
}

void Game::CreateNewPiece() {
    mPiece    = mNextPiece;
    mRotation = mNextRotation;
    mPosX     = (BOARD_WIDTH / 2) + mPieces->GetXInitialPosition(mPiece, mRotation);
    mPosY     = mPieces->GetYInitialPosition(mPiece, mRotation);

    mNextPiece    = GetRand(0, 6);
    mNextRotation = GetRand(0, 3);
}

int Game::AddLinesCleared(int lines) {
    if (lines == 0) return 0;
    static const int LINE_SCORES[5] = { 0, 100, 300, 500, 800 };
    int pts = (lines <= 4) ? LINE_SCORES[lines] : 800;
    mScore      += pts * mLevel;
    mTotalLines += lines;
    int newLevel = (mTotalLines / LINES_PER_LEVEL) + 1;
    if (newLevel > mLevel) { mLevel = newLevel; return mLevel; }
    return 0;
}

void Game::DrawPiece(int x, int y, int piece, int rotation, bool ghost) {
    Color col = ghost ? GRAY : PIECE_COLORS[piece];
    int pixX  = mBoard->GetXPosInPixels(x);
    int pixY  = mBoard->GetYPosInPixels(y);

    for (int i = 0; i < PIECE_BLOCKS; i++) {
        for (int j = 0; j < PIECE_BLOCKS; j++) {
            if (mPieces->GetBlockType(piece, rotation, j, i) != 0) {
                int bx1 = pixX + i * BLOCK_SIZE;
                int by1 = pixY + j * BLOCK_SIZE;
                int bx2 = bx1  + BLOCK_SIZE - 1;
                int by2 = by1  + BLOCK_SIZE - 1;
                if (ghost) {
                    mIO->DrawRectangle(bx1,   by1,   bx2,   by1+2, GRAY, false);
                    mIO->DrawRectangle(bx1,   by2-2, bx2,   by2,   GRAY, false);
                    mIO->DrawRectangle(bx1,   by1,   bx1+2, by2,   GRAY, false);
                    mIO->DrawRectangle(bx2-2, by1,   bx2,   by2,   GRAY, false);
                } else {
                    mIO->DrawRectangle(bx1, by1, bx2, by2, col);
                }
            }
        }
    }
}

void Game::DrawGhostPiece() {
    int ghostY = mPosY;
    while (mBoard->IsPossibleMovement(mPosX, ghostY + 1, mPiece, mRotation))
        ghostY++;
    if (ghostY != mPosY)
        DrawPiece(mPosX, ghostY, mPiece, mRotation, true);
}

void Game::DrawBoard() {
    int x1 = BOARD_POSITION - (BLOCK_SIZE * (BOARD_WIDTH / 2)) - 1;
    int x2 = BOARD_POSITION + (BLOCK_SIZE * (BOARD_WIDTH / 2));
    int y  = SCREEN_HEIGHT  - (BLOCK_SIZE * BOARD_HEIGHT);

    mIO->DrawRectangle(x1 - BOARD_LINE_WIDTH, y, x1, SCREEN_HEIGHT, BLUE, false);
    mIO->DrawRectangle(x2, y, x2 + BOARD_LINE_WIDTH, SCREEN_HEIGHT, BLUE, false);
    mIO->DrawRectangle(x1 - BOARD_LINE_WIDTH, SCREEN_HEIGHT - BOARD_LINE_WIDTH,
                       x2 + BOARD_LINE_WIDTH, SCREEN_HEIGHT, BLUE, false);

    int bx1 = x1 + 1;
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            int colorIdx = mBoard->GetBlockColor(i, j);
            if (colorIdx > 0) {
                Color col = PIECE_COLORS[colorIdx - 1];
                mIO->DrawRectangle(
                    bx1 + i * BLOCK_SIZE,
                    y   + j * BLOCK_SIZE,
                    bx1 + i * BLOCK_SIZE + BLOCK_SIZE - 1,
                    y   + j * BLOCK_SIZE + BLOCK_SIZE - 1,
                    col
                );
            }
        }
    }
}

void Game::DrawNextPiece() {
    mIO->DrawText(UI_PANEL_X, NEXT_PANEL_Y, "NEXT", WHITE, 16);

    int boxSize = 4 * BLOCK_SIZE + 10;
    int boxX    = UI_PANEL_X;
    int boxY    = NEXT_PANEL_Y + 24;
    mIO->DrawRectangle(boxX, boxY, boxX + boxSize, boxY + boxSize, GRAY, false);

    int minI = PIECE_BLOCKS, maxI = -1;
    int minJ = PIECE_BLOCKS, maxJ = -1;
    for (int i = 0; i < PIECE_BLOCKS; i++) {
        for (int j = 0; j < PIECE_BLOCKS; j++) {
            if (mPieces->GetBlockType(mNextPiece, mNextRotation, j, i) != 0) {
                if (i < minI) minI = i;
                if (i > maxI) maxI = i;
                if (j < minJ) minJ = j;
                if (j > maxJ) maxJ = j;
            }
        }
    }

    int pieceW  = (maxI - minI + 1) * BLOCK_SIZE;
    int pieceH  = (maxJ - minJ + 1) * BLOCK_SIZE;
    int offsetX = boxX + (boxSize - pieceW) / 2;
    int offsetY = boxY + (boxSize - pieceH) / 2;

    for (int i = 0; i < PIECE_BLOCKS; i++) {
        for (int j = 0; j < PIECE_BLOCKS; j++) {
            if (mPieces->GetBlockType(mNextPiece, mNextRotation, j, i) != 0) {
                int bx = offsetX + (i - minI) * BLOCK_SIZE;
                int by = offsetY + (j - minJ) * BLOCK_SIZE;
                mIO->DrawRectangle(bx, by, bx + BLOCK_SIZE - 1, by + BLOCK_SIZE - 1,
                                   PIECE_COLORS[mNextPiece]);
            }
        }
    }
}

void Game::DrawUI() {
    mIO->DrawText(UI_PANEL_X, BEST_Y,       "BEST",                         WHITE,  16);
    mIO->DrawText(UI_PANEL_X, BEST_Y  + 22, std::to_string(GetHighScore()), ORANGE, 18);

    mIO->DrawText(UI_PANEL_X, SCORE_Y,      "SCORE",                        WHITE,  16);
    mIO->DrawText(UI_PANEL_X, SCORE_Y + 22, std::to_string(mScore),         YELLOW, 18);

    mIO->DrawText(UI_PANEL_X, LEVEL_Y,      "LEVEL",                        WHITE,  16);
    mIO->DrawText(UI_PANEL_X, LEVEL_Y + 22, std::to_string(mLevel),         CYAN,   18);

    mIO->DrawText(UI_PANEL_X, LINES_Y,      "LINES",                        WHITE,  16);
    mIO->DrawText(UI_PANEL_X, LINES_Y + 22, std::to_string(mTotalLines),    GREEN,  18);

    mIO->DrawText(UI_PANEL_X, CONTROLS_Y,      "Z/UP: rotate", GRAY, 12);
    mIO->DrawText(UI_PANEL_X, CONTROLS_Y + 16, "X: hard drop", GRAY, 12);
    mIO->DrawText(UI_PANEL_X, CONTROLS_Y + 32, "P: pause",     GRAY, 12);
    mIO->DrawText(UI_PANEL_X, CONTROLS_Y + 48, "ESC: quit",    GRAY, 12);
}

void Game::DrawScene() {
    DrawBoard();
    DrawGhostPiece();
    DrawPiece(mPosX, mPosY, mPiece, mRotation, false);
    DrawNextPiece();
    DrawUI();
}