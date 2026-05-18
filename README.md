# Tetris

A classic Tetris clone written in C++ using SDL2. Features smooth gameplay with DAS (Delayed Auto Shift), ghost piece, wall kicks, sound effects, and persistent high score.

![Platform](https://img.shields.io/badge/platform-Windows-blue)
![Language](https://img.shields.io/badge/language-C%2B%2B17-orange)
![License](https://img.shields.io/badge/license-MIT-green)

---

## Features

- All 7 standard tetrominoes (O, I, L, J, S, Z, T) with correct colors
- Ghost piece showing where the active piece will land
- Hard drop (instant placement)
- Wall kick system (SRS-lite) so rotation doesn't get stuck at walls
- DAS — hold left/right to auto-repeat movement (170ms delay, 50ms repeat)
- Pause and resume
- Scoring system: single=100, double=300, triple=500, Tetris=800 (multiplied by level)
- Level progression every 10 lines; gravity speeds up each level
- Sound effects for drop, line clear, level up, and game over
- Persistent high score saved to `highscore.dat`

---

## Requirements


### Windows
Place these DLLs in the same directory as the executable:
- `SDL2.dll`
- `SDL2_ttf.dll`
- `SDL2_mixer.dll`

Download from [libsdl.org](https://libsdl.org).

---

## Build

```bash
make
```

This produces a binary called `tetris` in the project root.

To clean build artifacts:
```bash
make clean
```

---

## Run

Double-click `main.exe` or run it from the terminal.

```bash
./tetris
```

---

## Controls

| Key | Action |
|-----|--------|
| `←` / `→` | Move piece left / right |
| `↓` | Soft drop (move down faster) |
| `↑` or `Z` | Rotate piece |
| `X` | Hard drop (instant placement) |
| `P` | Pause / Resume |
| `Escape` | Quit |

---

## Project Structure

```
Tetris/
├── src/
│   ├── Main.cpp       # Game loop, input handling, DAS logic
│   ├── Game.cpp       # Scoring, level progression, drawing
│   ├── Board.cpp      # Grid state, collision, line clearing
│   ├── IO.cpp         # SDL2 rendering, audio, input events
│   └── Pieces.cpp     # Tetromino shapes and spawn positions
├── include/
│   ├── Game.h
│   ├── Board.h
│   ├── IO.h
│   └── Pieces.h
├── assets/
│   └── Roboto.ttf     # Font used for all UI text
├── drop.wav
├── line_clear.wav
├── level_up.wav
├── game_over.wav
└── Makefile
```

---

## Scoring

| Lines cleared | Base points |
|---------------|-------------|
| 1 (Single)    | 100         |
| 2 (Double)    | 300         |
| 3 (Triple)    | 500         |
| 4 (Tetris)    | 800         |

All scores are multiplied by the current level.

---

## License

MIT License — see [LICENSE](LICENSE).
