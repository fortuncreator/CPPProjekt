#include "board.h"
#include "raylib.h"

board::board() {
    grid.resize(SIZE, std::vector(SIZE, cellState::WATER));
}

bool board::isInside(int x, int y) const {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

cellState board::getCellState(int x, int y) const {
    if (!isInside(x, y)) return cellState::WATER;
    return grid[y][x];
}

bool board::receiveShot(int x, int y) {
    if (!isInside(x, y)) return false;

    if (grid[y][x] == cellState::SHIP) {
        grid[y][x] = cellState::HIT;
        return true;
    } else if (grid[y][x] == cellState::WATER) {
        grid[y][x] = cellState::MISS;
        return false;
    }
    return false;
}

// rysowanie planszy na ekranie
void board::draw(int startX, int startY, int cellSize, bool hideShips) const {
    for (int y = 0; y < SIZE; ++y) {
        for (int x = 0; x < SIZE; ++x) {
            // obliczenie pozycji pikselowej lewego gornego rogu komorki
            int cellX = startX + x * cellSize;
            int cellY = startY + y * cellSize;

            Color cellColor = SKYBLUE;
            cellState state = grid[y][x];

            switch (state) {
                case cellState::WATER:
                    cellColor = LIGHTGRAY; // Pusta woda
                    break;
                case cellState::SHIP:
                    // Jeśli statki mają być ukryte (plansza wroga), rysujemy jak wodę
                    cellColor = hideShips ? LIGHTGRAY : DARKGRAY;
                    break;
                case cellState::MISS:
                    cellColor = SKYBLUE;   // Pudło
                    break;
                case cellState::HIT:
                    cellColor = RED;       // Trafienie
                    break;
            }

            // 1. Rysujemy wypełnienie kafelka
            DrawRectangle(cellX, cellY, cellSize, cellSize, cellColor);
            // 2. Rysujemy czarną ramkę wokół kafelka
            DrawRectangleLines(cellX, cellY, cellSize, cellSize, BLACK);
        }
    }
}