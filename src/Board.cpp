#include "Board.h"
#include "raylib.h"

Board::Board() {
    grid.resize(SIZE, std::vector(SIZE, cellState::WATER));
}

bool Board::isInside(int x, int y) const {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

cellState Board::getCellState(int x, int y) const {
    if (!isInside(x, y)) return cellState::WATER;
    return grid[y][x];
}

// Weryfikacja poprawności postawienia statku
bool Board::canPlaceShip(const std::shared_ptr<Ship>& ship) const {
    if (!ship) return false; // zabezpieczenie przed pustym wskaźnikiem
    // Pobieramy listę wszystkich kafelków, które zajmie ten statek
    std::vector<std::pair<int, int>> coords = ship->getOccupiedCoords();

    for (const auto& coord : coords) {
        int cx = coord.first;
        int cy = coord.second;

        // 1. Sprawdzamy, czy maszt nie wystaje poza krawędź planszy
        if (!isInside(cx, cy)) {
            return false;
        }

        // 2. Sprawdzamy, czy pole nie jest już zajęte przez inny okręt
        if (grid[cy][cx] != cellState::WATER) {
            return false;
        }
    }

    return true; // Wszystkie pola są wolne i wewnątrz planszy
}

// Właściwe postawienie statku
bool Board::placeShip(std::shared_ptr<Ship> ship) {
    if (!canPlaceShip(ship)) {
        return false; // Nie można postawić w tym miejscu
    }

    // Oznaczamy pola na siatce jako SHIP
    for (const auto& coord : ship->getOccupiedCoords()) {
        grid[coord.second][coord.first] = cellState::SHIP;
    }

    // Dodajemy okręt do naszej floty
    ships.push_back(ship);
    return true;
}

bool Board::receiveShot(int x, int y) {
    if (!isInside(x, y)) return false;

    if (grid[y][x] == cellState::SHIP) {
        grid[y][x] = cellState::HIT;
        // Szukamy statku stojącego na tym polu i zadajemy mu 1 punkt obrażeń
        for (auto& ship : ships) {
            if (ship->occupies(x, y)) {
                ship->hit();
                break; // Jeden kafelek = jeden statek, więc przerywamy pętlę
            }
        }
        return true;
    } else if (grid[y][x] == cellState::WATER) {
        grid[y][x] = cellState::MISS;
        return false;
    }
    return false;
}

// rysowanie planszy na ekranie
void Board::draw(int startX, int startY, int cellSize, bool hideShips) const {
    for (int y = 0; y < SIZE; ++y) {
        for (int x = 0; x < SIZE; ++x) {
            // obliczenie pozycji pikselowej lewego gornego rogu komorki
            int cellX = startX + x * cellSize;
            int cellY = startY + y * cellSize;

            Color cellColor = SKYBLUE;
            cellState state = grid[y][x];

            switch (state) {
                case cellState::WATER:
                    cellColor = WHITE;   // Biała woda zamiast LIGHTGRAY
                    break;
                case cellState::SHIP:
                    // Zawsze WHITE - pod Twoimi statkami kafelki też są białe,
                    // dzięki czemu znikają białe piksele przy krawędziach PNG
                    cellColor = WHITE;
                    break;
                case cellState::MISS:
                    cellColor = SKYBLUE; // Pudło (wyraźnie odetnie się od bieli)
                    break;
                case cellState::HIT:
                    cellColor = RED;     // Trafienie
                    break;
            }

            // 1. Rysujemy wypełnienie kafelka
            DrawRectangle(cellX, cellY, cellSize, cellSize, cellColor);
            // 2. Rysujemy czarną ramkę wokół kafelka
            DrawRectangleLines(cellX, cellY, cellSize, cellSize, BLACK);
        }
    }
}
// Zwraca stałą referencję do listy statków na planszy (tylko do odczytu, bez kopiowania danych)
const std::vector<std::shared_ptr<Ship>>& Board::getShips() const {
    return ships;
}

// Sprawdza, czy wszystkie statki na planszy zostały zatopione (warunek końca gry)
bool Board::allShipsSunk() const {
    if (ships.empty()) return false; // Pusta plansza nie oznacza jeszcze wygranej

    for (const auto& ship : ships) {
        if (!ship->isSunk()) {
            return false; // Znalazł się przynajmniej jeden cały statek
        }
    }
    return true; // Każdy statek ma isSunk() == true
}

void Board::clear() {
    for (int y = 0; y < SIZE; ++y) {
        for (int x = 0; x < SIZE; ++x) {
            grid[y][x] = cellState::WATER;
        }
    }
    ships.clear();
}

bool Board::hasBeenShot(int x, int y) const {
    if (!isInside(x, y)) return true;
    return grid[y][x] == cellState::HIT || grid[y][x] == cellState::MISS;
}

bool Board::isShipSunkAt(int x, int y) const {
    for (const auto& ship : ships) {
        if (ship->occupies(x, y)) {
            return ship->isSunk();
        }
    }
    return false;
}

void Board::drawHitOverlays(int startX, int startY, int cellSize) const {
    for (int y = 0; y < SIZE; ++y) {
        for (int x = 0; x < SIZE; ++x) {
            if (grid[y][x] == cellState::HIT) {
                int cx = startX + x * cellSize;
                int cy = startY + y * cellSize;
                DrawRectangle(cx, cy, cellSize, cellSize, Fade(RED, 0.45f));
                DrawLineEx({ static_cast<float>(cx + 6), static_cast<float>(cy + 6) },
                           { static_cast<float>(cx + cellSize - 6), static_cast<float>(cy + cellSize - 6) },
                           3.0f, WHITE);
                DrawLineEx({ static_cast<float>(cx + cellSize - 6), static_cast<float>(cy + 6) },
                           { static_cast<float>(cx + 6), static_cast<float>(cy + cellSize - 6) },
                           3.0f, WHITE);
            }
        }
    }
}

void Board::scanCell(int x, int y) {
    if (!isInside(x, y)) return;
    if (grid[y][x] == cellState::WATER) {
        grid[y][x] = cellState::MISS;
    }
}

bool Board::hitRandomShipCell() {
    std::vector<std::pair<int, int>> targets;

    // Zbieramy wszystkie jeszcze nietrafione pola wrogich statków
    for (int y = 0; y < SIZE; ++y) {
        for (int x = 0; x < SIZE; ++x) {
            if (grid[y][x] == cellState::SHIP) {
                targets.emplace_back(x, y);
            }
        }
    }

    if (targets.empty()) return false;

    int idx = GetRandomValue(0, static_cast<int>(targets.size()) - 1);
    return receiveShot(targets[idx].first, targets[idx].second);
}