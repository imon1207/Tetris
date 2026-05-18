#pragma once
#include "Pieces.h"

static constexpr int BOARD_LINE_WIDTH      = 6;
static constexpr int BLOCK_SIZE            = 20;
static constexpr int BOARD_POSITION        = 320;
static constexpr int BOARD_WIDTH           = 10;
static constexpr int BOARD_HEIGHT          = 20;
static constexpr int MIN_VERTICAL_MARGIN   = 20;
static constexpr int MIN_HORIZONTAL_MARGIN = 20;
static constexpr int PIECE_BLOCKS          = 5;
static constexpr int SCREEN_HEIGHT         = 480;

// Board stores piece-color index (1-7) so stored blocks keep their piece color
// 0 = free
class Board {
public:
    Board(Pieces* pieces);

    int  GetXPosInPixels    (int pos);
    int  GetYPosInPixels    (int pos);
    bool IsFreeBlock        (int x, int y);
    int  GetBlockColor      (int x, int y);   // returns piece color index (0=free)
    bool IsPossibleMovement (int x, int y, int piece, int rotation);
    void StorePiece         (int x, int y, int piece, int rotation);
    int  DeletePossibleLines();               // returns number of lines cleared
    bool IsGameOver         ();

private:
    int     mBoard[BOARD_WIDTH][BOARD_HEIGHT]; // 0=free, 1-7=piece color index
    Pieces* mPieces;

    void InitBoard();
    void DeleteLine(int y);
};