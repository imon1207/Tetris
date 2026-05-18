#include "IO.h"
#include <cstdlib>
#include <cstdio>
#include <map>

const SDL_Color IO::COLORS[COLOR_MAX] = {
    {  0,   0,   0, 255},  // BLACK
    {220,  50,  50, 255},  // RED
    { 50, 205,  50, 255},  // GREEN
    { 50, 100, 220, 255},  // BLUE
    {  0, 220, 220, 255},  // CYAN
    {180,  50, 220, 255},  // MAGENTA
    {230, 210,  30, 255},  // YELLOW
    {220, 220, 220, 255},  // WHITE
    {230, 120,  30, 255},  // ORANGE
    { 90,  90,  90, 255},  // GRAY
};

IO::IO() : mWindow(nullptr), mRenderer(nullptr), mWidth(640), mHeight(480) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); exit(1);
    }
    if (TTF_Init() < 0) {
        fprintf(stderr, "TTF_Init: %s\n", TTF_GetError()); exit(1);
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 1, 512) < 0) {
        fprintf(stderr, "Mix_OpenAudio: %s\n", Mix_GetError());
    }

    mWindow = SDL_CreateWindow("Tetris",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        mWidth, mHeight, SDL_WINDOW_SHOWN);
    if (!mWindow) { fprintf(stderr, "Window: %s\n", SDL_GetError()); exit(1); }

    mRenderer = SDL_CreateRenderer(mWindow, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!mRenderer) { fprintf(stderr, "Renderer: %s\n", SDL_GetError()); exit(1); }

    for (int i = 0; i < SFX_MAX; i++) mSounds[i] = nullptr;
    LoadSounds();
}

IO::~IO() {
    for (int i = 0; i < SFX_MAX; i++)
        if (mSounds[i]) Mix_FreeChunk(mSounds[i]);
    Mix_CloseAudio();
    TTF_Quit();
    if (mRenderer) SDL_DestroyRenderer(mRenderer);
    if (mWindow)   SDL_DestroyWindow(mWindow);
    SDL_Quit();
}

void IO::LoadSounds() {
    const char* files[SFX_MAX] = {
        "drop.wav", "line_clear.wav", "level_up.wav", "game_over.wav"
    };
    for (int i = 0; i < SFX_MAX; i++)
        mSounds[i] = Mix_LoadWAV(files[i]);
}

void IO::PlaySound(Sound sfx) {
    if (mSounds[sfx]) Mix_PlayChannel(-1, mSounds[sfx], 0);
}

TTF_Font* IO::GetFont(int size) {
    static std::map<int, TTF_Font*> cache;
    auto it = cache.find(size);
    if (it != cache.end()) return it->second;

    TTF_Font* font = TTF_OpenFont("assets/Roboto.ttf", size);
    if (!font)
        fprintf(stderr, "Font load failed: %s\n", TTF_GetError());

    cache[size] = font;
    return font;
}

void IO::DrawText(int x, int y, const std::string& text, Color c, int size) {
    TTF_Font* font = GetFont(size);
    if (!font) return;

    SDL_Surface* surf = TTF_RenderText_Blended(font, text.c_str(), COLORS[c]);
    if (!surf) return;

    SDL_Texture* tex = SDL_CreateTextureFromSurface(mRenderer, surf);
    SDL_Rect dst = { x, y, surf->w, surf->h };
    SDL_FreeSurface(surf);
    if (!tex) return;

    SDL_RenderCopy(mRenderer, tex, nullptr, &dst);
    SDL_DestroyTexture(tex);
}

void IO::ClearScreen() {
    SDL_SetRenderDrawColor(mRenderer, 15, 15, 20, 255);
    SDL_RenderClear(mRenderer);
}

void IO::DrawRectangle(int x1, int y1, int x2, int y2, Color col, bool border) {
    SDL_Color c = COLORS[col];
    SDL_Rect rect = { x1, y1, x2 - x1, y2 - y1 };

    SDL_SetRenderDrawColor(mRenderer, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(mRenderer, &rect);

    if (border) {
        SDL_SetRenderDrawColor(mRenderer,
            (Uint8)SDL_min(c.r + 60, 255),
            (Uint8)SDL_min(c.g + 60, 255),
            (Uint8)SDL_min(c.b + 60, 255), 255);
        SDL_RenderDrawLine(mRenderer, x1, y1, x2-1, y1);
        SDL_RenderDrawLine(mRenderer, x1, y1, x1,   y2-1);
        SDL_SetRenderDrawColor(mRenderer, c.r/3, c.g/3, c.b/3, 255);
        SDL_RenderDrawLine(mRenderer, x1,   y2-1, x2-1, y2-1);
        SDL_RenderDrawLine(mRenderer, x2-1, y1,   x2-1, y2-1);
    }
}

void IO::UpdateScreen() { SDL_RenderPresent(mRenderer); }
int  IO::GetScreenHeight() { return mHeight; }
int  IO::GetScreenWidth()  { return mWidth;  }

InputEvent IO::PollEvents() {
    InputEvent result;
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                result.quit = true;
                break;
            case SDL_KEYDOWN:
                result.keyDown = true;
                result.key     = event.key.keysym.sym;
                break;
            case SDL_KEYUP:
                result.keyUp     = true;
                result.keyUpCode = event.key.keysym.sym;
                break;
        }
    }
    return result;
}

int IO::Getkey() {
    SDL_Event event;
    while (true) {
        SDL_WaitEvent(&event);
        if (event.type == SDL_KEYDOWN) return event.key.keysym.sym;
        if (event.type == SDL_QUIT)    exit(0);
    }
}

bool IO::IsKeyDown(SDL_Keycode key) {
    SDL_PumpEvents();
    const Uint8* state = SDL_GetKeyboardState(nullptr);
    return state[SDL_GetScancodeFromKey(key)] != 0;
}