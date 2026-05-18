#include "Board.h"
#include <cstring>

Board::Board(Pieces* pieces)
    : mPieces(pieces)
{
    InitBoard();
}

void Board::InitBoard() {
    memset(mBoard, 0, sizeof(mBoard));
}

int Board::GetXPosInPixels(int pos) {
    return (BOARD_POSITION - (BLOCK_SIZE * (BOARD_WIDTH / 2))) + (pos * BLOCK_SIZE);
}

int Board::GetYPosInPixels(int pos) {
    return (SCREEN_HEIGHT - (BLOCK_SIZE * BOARD_HEIGHT)) + (pos * BLOCK_SIZE);
}

bool Board::IsFreeBlock(int x, int y) {
    return mBoard[x][y] == 0;
}

int Board::GetBlockColor(int x, int y) {
    return mBoard[x][y];
}

bool Board::IsPossibleMovement(int x, int y, int piece, int rotation) {
    for (int i1 = x, i2 = 0; i1 < x + PIECE_BLOCKS; i1++, i2++) {
        for (int j1 = y, j2 = 0; j1 < y + PIECE_BLOCKS; j1++, j2++) {
            if (i1 < 0 || i1 > BOARD_WIDTH - 1 || j1 > BOARD_HEIGHT - 1) {
                if (mPieces->GetBlockType(piece, rotation, j2, i2) != 0)
                    return false;
            }
            if (j1 >= 0) {
                if (mPieces->GetBlockType(piece, rotation, j2, i2) != 0 &&
                    !IsFreeBlock(i1, j1))
                    return false;
            }
        }
    }
    return true;
}

void Board::StorePiece(int x, int y, int piece, int rotation) {
    int colorVal = piece + 1;
    for (int i1 = x, i2 = 0; i1 < x + PIECE_BLOCKS; i1++, i2++) {
        for (int j1 = y, j2 = 0; j1 < y + PIECE_BLOCKS; j1++, j2++) {
            if (mPieces->GetBlockType(piece, rotation, j2, i2) != 0)
                mBoard[i1][j1] = colorVal;
        }
    }
}

void Board::DeleteLine(int y) {
    for (int j = y; j > 0; j--)
        for (int i = 0; i < BOARD_WIDTH; i++)
            mBoard[i][j] = mBoard[i][j - 1];
    for (int i = 0; i < BOARD_WIDTH; i++)
        mBoard[i][0] = 0;
}

int Board::DeletePossibleLines() {
    int cleared = 0;
    for (int j = 0; j < BOARD_HEIGHT; j++) {
        int i = 0;
        while (i < BOARD_WIDTH && mBoard[i][j] != 0) i++;
        if (i == BOARD_WIDTH) {
            DeleteLine(j);
            cleared++;
        }
    }
    return cleared;
}

bool Board::IsGameOver() {
    for (int i = 0; i < BOARD_WIDTH; i++)
        if (mBoard[i][0] != 0) return true;
    return false;
}