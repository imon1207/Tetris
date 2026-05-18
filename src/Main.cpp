#define SDL_MAIN_HANDLED
#include "Game.h"
#include <SDL2/SDL.h>
#include <cstdio>
#include <string>

// DAS settings (milliseconds)
static constexpr int DAS_DELAY  = 170;
static constexpr int DAS_REPEAT = 50;

// Wall kick offsets to try on failed rotation (SRS-lite)
static constexpr int KICK_OFFSETS[] = { 1, -1, 2, -2 };
static constexpr int KICK_COUNT     = 4;

static void HandleGameOver(Game& mGame, IO& mIO) {
    mIO.PlaySound(SFX_GAME_OVER);
    mIO.ClearScreen();
    mGame.DrawScene();
    int cx = BOARD_CENTER_X - 80;
    mIO.DrawText(cx,      PAUSE_TEXT_Y - 30, "GAME OVER",                              RED,   36);
    mIO.DrawText(cx + 10, PAUSE_TEXT_Y + 20, "Score: " + std::to_string(mGame.mScore), WHITE, 20);
    mIO.DrawText(cx + 20, PAUSE_TEXT_Y + 50, "Press any key",                          GRAY,  16);
    mIO.UpdateScreen();
    mIO.Getkey();
    mGame.SaveHighScore();
}

int main(int /*argc*/, char* /*argv*/[]) {
    IO     mIO;
    Pieces mPieces;
    Board  mBoard(&mPieces);
    Game   mGame(&mBoard, &mPieces, &mIO);

    unsigned long mTime1    = SDL_GetTicks();
    bool          mPaused   = false;

    // DAS state
    SDL_Keycode dasKey       = SDLK_UNKNOWN;
    int         dasTimer     = 0;
    bool        dasRepeating = false;

    while (!mIO.IsKeyDown(SDLK_ESCAPE)) {

        InputEvent ev = mIO.PollEvents();

        if (ev.quit) break;

        // --- DAS key release ---
        if (ev.keyUp && ev.keyUpCode == dasKey) {
            dasKey       = SDLK_UNKNOWN;
            dasRepeating = false;
        }

        // --- Pause toggle ---
        if (ev.keyDown && ev.key == SDLK_p) {
            mPaused = !mPaused;
            mTime1  = SDL_GetTicks();
        }

        if (mPaused) {
            mIO.ClearScreen();
            mGame.DrawScene();
            mIO.DrawText(BOARD_CENTER_X - 70, PAUSE_TEXT_Y,      "PAUSED",      WHITE, 40);
            mIO.DrawText(BOARD_CENTER_X - 55, PAUSE_TEXT_Y + 50, "P to resume", GRAY,  16);
            mIO.UpdateScreen();
            SDL_Delay(16);
            continue;
        }

        // --- Start DAS for left/right on fresh keydown ---
        if (ev.keyDown && (ev.key == SDLK_LEFT || ev.key == SDLK_RIGHT)) {
            dasKey       = ev.key;
            dasTimer     = SDL_GetTicks();
            dasRepeating = false;
        }

        // --- DAS repeat fire ---
        SDL_Keycode instantKey = ev.keyDown ? ev.key : SDLK_UNKNOWN;
        if (dasKey != SDLK_UNKNOWN) {
            int now       = SDL_GetTicks();
            int elapsed   = now - dasTimer;
            int threshold = dasRepeating ? DAS_REPEAT : DAS_DELAY;
            if (elapsed >= threshold) {
                instantKey   = dasKey;
                dasTimer     = now;
                dasRepeating = true;
            }
        }

        // --- Input handling ---
        if (instantKey != SDLK_UNKNOWN) {
            switch (instantKey) {
                case SDLK_RIGHT:
                    if (mBoard.IsPossibleMovement(mGame.mPosX + 1, mGame.mPosY,
                                                   mGame.mPiece, mGame.mRotation))
                        mGame.mPosX++;
                    break;

                case SDLK_LEFT:
                    if (mBoard.IsPossibleMovement(mGame.mPosX - 1, mGame.mPosY,
                                                   mGame.mPiece, mGame.mRotation))
                        mGame.mPosX--;
                    break;

                case SDLK_DOWN:
                    if (mBoard.IsPossibleMovement(mGame.mPosX, mGame.mPosY + 1,
                                                   mGame.mPiece, mGame.mRotation))
                        mGame.mPosY++;
                    break;

                case SDLK_UP:
                case SDLK_z: {
                    int newRot = (mGame.mRotation + 1) % 4;
                    if (mBoard.IsPossibleMovement(mGame.mPosX, mGame.mPosY,
                                                   mGame.mPiece, newRot)) {
                        mGame.mRotation = newRot;
                    } else {
                        for (int k = 0; k < KICK_COUNT; k++) {
                            int kickX = mGame.mPosX + KICK_OFFSETS[k];
                            if (mBoard.IsPossibleMovement(kickX, mGame.mPosY,
                                                           mGame.mPiece, newRot)) {
                                mGame.mPosX     = kickX;
                                mGame.mRotation = newRot;
                                break;
                            }
                        }
                    }
                    break;
                }

                case SDLK_x: {
                    while (mBoard.IsPossibleMovement(mGame.mPosX, mGame.mPosY,
                                                      mGame.mPiece, mGame.mRotation))
                        mGame.mPosY++;

                    mBoard.StorePiece(mGame.mPosX, mGame.mPosY - 1,
                                      mGame.mPiece, mGame.mRotation);
                    mIO.PlaySound(SFX_DROP);

                    int lines = mBoard.DeletePossibleLines();
                    if (lines > 0) {
                        int levelUp = mGame.AddLinesCleared(lines);
                        if (levelUp) mIO.PlaySound(SFX_LEVEL_UP);
                        else         mIO.PlaySound(SFX_LINE_CLEAR);
                    }

                    if (mBoard.IsGameOver()) {
                        HandleGameOver(mGame, mIO);
                        return 0;
                    }
                    mGame.CreateNewPiece();
                    mTime1 = SDL_GetTicks();
                    break;
                }
            }
        }

        // --- Gravity ---
        unsigned long mTime2 = SDL_GetTicks();
        if ((mTime2 - mTime1) > (unsigned long)mGame.GetWaitTime()) {
            if (mBoard.IsPossibleMovement(mGame.mPosX, mGame.mPosY + 1,
                                           mGame.mPiece, mGame.mRotation)) {
                mGame.mPosY++;
            } else {
                mBoard.StorePiece(mGame.mPosX, mGame.mPosY,
                                  mGame.mPiece, mGame.mRotation);
                mIO.PlaySound(SFX_DROP);

                int lines = mBoard.DeletePossibleLines();
                if (lines > 0) {
                    int levelUp = mGame.AddLinesCleared(lines);
                    if (levelUp) mIO.PlaySound(SFX_LEVEL_UP);
                    else         mIO.PlaySound(SFX_LINE_CLEAR);
                }

                if (mBoard.IsGameOver()) {
                    HandleGameOver(mGame, mIO);
                    return 0;
                }
                mGame.CreateNewPiece();
            }
            mTime1 = SDL_GetTicks();
        }

        // --- Draw ---
        mIO.ClearScreen();
        mGame.DrawScene();
        mIO.UpdateScreen();

        SDL_Delay(16);
    }

    mGame.SaveHighScore();
    return 0;
}