#pragma once

class Pieces {
public:
    int GetBlockType       (int piece, int rotation, int x, int y);
    int GetXInitialPosition(int piece, int rotation);
    int GetYInitialPosition(int piece, int rotation);
};
