CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
LDFLAGS  = -lSDL2 -lSDL2_ttf -lSDL2_mixer

SRC      = src/Main.cpp src/IO.cpp src/Board.cpp src/Game.cpp src/Pieces.cpp
TARGET   = tetris

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean

