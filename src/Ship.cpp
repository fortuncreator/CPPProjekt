#include "Ship.h"

// ============================================================================
// KLASA BAZOWA: Ship
// Tutaj trafia tylko to, co działa IDENTYCZNIE dla każdego kształtu statku.
// ============================================================================

Ship::Ship(int startX, int startY, Orientation orientation)
    : x(startX), y(startY), orientation(orientation), hits(0) {}

int Ship::getX() const { return x; }
int Ship::getY() const { return y; }
Orientation Ship::getOrientation() const { return orientation; }
int Ship::getHits() const { return hits; }

void Ship::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

void Ship::setOrientation(Orientation newOrientation) {
    orientation = newOrientation;
}

void Ship::rotate() {
    orientation = (orientation == Orientation::VERTICAL) ? Orientation::HORIZONTAL : Orientation::VERTICAL;
}

void Ship::hit() {
    // Wywołujemy getSize() zamiast pola 'size', bo każdy podtyp sam wie, ile ma HP.
    // Dzięki 'virtual' w Ship.h program sam wywoła odpowiednią wersję getSize().
    if (hits < getSize()) {
        hits++;
    }
}

bool Ship::isSunk() const {
    return hits >= getSize();
}

bool Ship::occupies(int gridX, int gridY) const {
    // Tutaj też działa polimorfizm: getOccupiedCoords() zwróci listę pól
    // właściwą dla konkretnego kształtu (np. L, T, O albo prostego).
    for (const auto& coord : getOccupiedCoords()) {
        if (coord.first == gridX && coord.second == gridY) {
            return true;
        }
    }
    return false;
}

// Domyślne rysowanie - zaprojektowane pod klasyczne statki o szerokości 1 kratki.
// Statki nieregularne (L, T, 2x2, O) nadpisują tę metodę swoimi wersjami poniżej.
void Ship::draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const {
    Rectangle sourceRec = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };

    if (orientation == Orientation::VERTICAL) {
        Rectangle destRec = {
            static_cast<float>(boardStartX + x * cellSize),
            static_cast<float>(boardStartY + y * cellSize),
            static_cast<float>(cellSize),
            static_cast<float>(getSize() * cellSize)
        };
        DrawTexturePro(texture, sourceRec, destRec, { 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        // Obrót o 90 stopni w prawo: przesuwamy punkt startowy w prawo o długość statku,
        // bo obracamy wokół lewego górnego rogu (origin = 0,0)
        Rectangle destRec = {
            static_cast<float>(boardStartX + (x + getSize()) * cellSize),
            static_cast<float>(boardStartY + y * cellSize),
            static_cast<float>(cellSize),
            static_cast<float>(getSize() * cellSize)
        };
        DrawTexturePro(texture, sourceRec, destRec, { 0.0f, 0.0f }, 90.0f, WHITE);
    }
}

// ============================================================================
// 1. StraightShip - klasyczne statki proste (1x1 do 5x1)
// Nie musi nadpisywać draw(), bo domyślne Ship::draw() już do niego pasuje.
// ============================================================================

StraightShip::StraightShip(int size, int startX, int startY, Orientation orientation)
    : Ship(startX, startY, orientation), size(size) {}

int StraightShip::getSize() const {
    return size;
}

int StraightShip::getTextureIndex() const {
    return size - 1; // Rozmiary 1..5 odpowiadają indeksom 0..4 (ship1.png - ship5.png)
}

std::vector<std::pair<int, int>> StraightShip::getOccupiedCoords() const {
    std::vector<std::pair<int, int>> coords;
    coords.reserve(size);

    for (int i = 0; i < size; ++i) {
        if (orientation == Orientation::VERTICAL) {
            coords.emplace_back(x, y + i);
        } else {
            coords.emplace_back(x + i, y);
        }
    }
    return coords;
}

// ============================================================================
// 2. LShapeShip - statek w kształcie litery L (4 kratki, obrys 2x3)
// ============================================================================

LShapeShip::LShapeShip(int startX, int startY, Orientation orientation)
    : Ship(startX, startY, orientation) {}

int LShapeShip::getSize() const {
    return 4;
}

int LShapeShip::getTextureIndex() const {
    return 5; // Indeks 5: assets/shipL.png
}

std::vector<std::pair<int, int>> LShapeShip::getOccupiedCoords() const {
    if (orientation == Orientation::VERTICAL) {
        // Kształt L w pionie (2 kolumny x 3 wiersze):
        // [#][ . ]
        // [#][ . ]
        // [#][ # ]
        return {
            {x,     y},
            {x,     y + 1},
            {x,     y + 2},
            {x + 1, y + 2}
        };
    } else {
        // Kształt L po obrocie o 90 stopni w prawo (3 kolumny x 2 wiersze):
        // [#][#][#]
        // [#][ . ][ . ]
        return {
            {x,     y},
            {x + 1, y},
            {x + 2, y},
            {x,     y + 1}
        };
    }
}

void LShapeShip::draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const {
    Rectangle sourceRec = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };

    if (orientation == Orientation::VERTICAL) {
        Rectangle destRec = {
            static_cast<float>(boardStartX + x * cellSize),
            static_cast<float>(boardStartY + y * cellSize),
            static_cast<float>(2 * cellSize), // szerokość 2 kratki
            static_cast<float>(3 * cellSize)  // wysokość 3 kratki
        };
        DrawTexturePro(texture, sourceRec, destRec, { 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        // Po obrocie o 90 st. wysokość (3 kratki) staje się szerokością, więc przesuwamy X o +3
        Rectangle destRec = {
            static_cast<float>(boardStartX + (x + 3) * cellSize),
            static_cast<float>(boardStartY + y * cellSize),
            static_cast<float>(2 * cellSize),
            static_cast<float>(3 * cellSize)
        };
        DrawTexturePro(texture, sourceRec, destRec, { 0.0f, 0.0f }, 90.0f, WHITE);
    }
}

// ============================================================================
// 3. SquareShip - platforma radarowa 2x2 (4 kratki)
// Kwadrat jest symetryczny, więc obrót nie zmienia ani pól, ani rysowania.
// ============================================================================

SquareShip::SquareShip(int startX, int startY, Orientation orientation)
    : Ship(startX, startY, orientation) {}

int SquareShip::getSize() const {
    return 4;
}

int SquareShip::getTextureIndex() const {
    return 6; // Indeks 6: assets/ship2x2.png
}

std::vector<std::pair<int, int>> SquareShip::getOccupiedCoords() const {
    return {
        {x,     y},     {x + 1, y},
        {x,     y + 1}, {x + 1, y + 1}
    };
}

void SquareShip::draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const {
    Rectangle sourceRec = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
    Rectangle destRec = {
        static_cast<float>(boardStartX + x * cellSize),
        static_cast<float>(boardStartY + y * cellSize),
        static_cast<float>(2 * cellSize),
        static_cast<float>(2 * cellSize)
    };
    DrawTexturePro(texture, sourceRec, destRec, { 0.0f, 0.0f }, 0.0f, WHITE);
}

// ============================================================================
// 4. RingShip - baza morska 3x3 z pustym środkiem (8 kratek)
// ============================================================================

RingShip::RingShip(int startX, int startY, Orientation orientation)
    : Ship(startX, startY, orientation) {}

int RingShip::getSize() const {
    return 8;
}

int RingShip::getTextureIndex() const {
    return 7; // Indeks 7: assets/shipO.png
}

std::vector<std::pair<int, int>> RingShip::getOccupiedCoords() const {
    // Celowo pomijamy środek (x + 1, y + 1) - tam jest czysta woda
    return {
        {x,     y},     {x + 1, y},     {x + 2, y},
        {x,     y + 1},                 {x + 2, y + 1},
        {x,     y + 2}, {x + 1, y + 2}, {x + 2, y + 2}
    };
}

void RingShip::draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const {
    Rectangle sourceRec = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
    Rectangle destRec = {
        static_cast<float>(boardStartX + x * cellSize),
        static_cast<float>(boardStartY + y * cellSize),
        static_cast<float>(3 * cellSize),
        static_cast<float>(3 * cellSize)
    };
    DrawTexturePro(texture, sourceRec, destRec, { 0.0f, 0.0f }, 0.0f, WHITE);
}

// ============================================================================
// 5. TShapeShip - pancernik w kształcie litery T (5 kratek, obrys 3x3)
// ============================================================================

TShapeShip::TShapeShip(int startX, int startY, Orientation orientation)
    : Ship(startX, startY, orientation) {}

int TShapeShip::getSize() const {
    return 5;
}

int TShapeShip::getTextureIndex() const {
    return 8; // Indeks 8: assets/shipT.png
}

std::vector<std::pair<int, int>> TShapeShip::getOccupiedCoords() const {
    if (orientation == Orientation::VERTICAL) {
        // Belka u góry, kadłub w dół:
        // [#][#][#]
        // [ . ][#][ . ]
        // [ . ][#][ . ]
        return {
            {x,     y}, {x + 1, y}, {x + 2, y},
                        {x + 1, y + 1},
                        {x + 1, y + 2}
        };
    } else {
        // Po obrocie o 90 st. w prawo - belka po prawej, kadłub w lewo:
        // [ . ][ . ][#]
        // [#][#][#]
        // [ . ][ . ][#]
        return {
                                    {x + 2, y},
            {x, y + 1}, {x + 1, y + 1}, {x + 2, y + 1},
                                    {x + 2, y + 2}
        };
    }
}

void TShapeShip::draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const {
    Rectangle sourceRec = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };

    if (orientation == Orientation::VERTICAL) {
        Rectangle destRec = {
            static_cast<float>(boardStartX + x * cellSize),
            static_cast<float>(boardStartY + y * cellSize),
            static_cast<float>(3 * cellSize),
            static_cast<float>(3 * cellSize)
        };
        DrawTexturePro(texture, sourceRec, destRec, { 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        Rectangle destRec = {
            static_cast<float>(boardStartX + (x + 3) * cellSize),
            static_cast<float>(boardStartY + y * cellSize),
            static_cast<float>(3 * cellSize),
            static_cast<float>(3 * cellSize)
        };
        DrawTexturePro(texture, sourceRec, destRec, { 0.0f, 0.0f }, 90.0f, WHITE);
    }
}