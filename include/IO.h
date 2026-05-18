#pragma once
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <string>

enum Color { BLACK, RED, GREEN, BLUE, CYAN, MAGENTA, YELLOW, WHITE, ORANGE, GRAY, COLOR_MAX };
enum Sound { SFX_DROP, SFX_LINE_CLEAR, SFX_LEVEL_UP, SFX_GAME_OVER, SFX_MAX };

// Unified input event — Main.cpp works with these, never raw SDL events
struct InputEvent {
    bool quit     = false;
    bool keyDown  = false;
    SDL_Keycode key = SDLK_UNKNOWN;
    bool keyUp    = false;
    SDL_Keycode keyUpCode = SDLK_UNKNOWN;
};

class IO {
public:
    IO();
    ~IO();

    void DrawRectangle(int x1, int y1, int x2, int y2, Color c, bool border = true);
    void DrawText     (int x, int y, const std::string& text, Color c, int size = 18);
    void ClearScreen  ();
    void UpdateScreen ();

    int  GetScreenHeight();
    int  GetScreenWidth ();

    // Polls all pending SDL events and returns the aggregated result.
    // Main.cpp calls this once per frame — all event handling lives here.
    InputEvent PollEvents();

    // Blocks until a key is pressed (used for game over / pause screens)
    int Getkey();

    bool IsKeyDown(SDL_Keycode key);

    void PlaySound(Sound sfx);

private:
    SDL_Window*   mWindow;
    SDL_Renderer* mRenderer;
    int           mWidth, mHeight;

    Mix_Chunk* mSounds[SFX_MAX];
    TTF_Font*  GetFont(int size);

    static const SDL_Color COLORS[COLOR_MAX];
    void LoadSounds();
};