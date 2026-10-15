#include "Ship.h"

Ship::Ship(int size, int startX, int startY, Orientation orientation) : size(size), x(startX), y(startY), orientation(orientation), hits(0) {}

int Ship::getSize() const { return size; }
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
    if (hits < size) {
        hits++;
    }
}

bool Ship::isSunk() const {
    return hits >= size;
}

std::vector<std::pair<int, int>> Ship::getOccupiedCoords() const {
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

bool Ship::occupies(int gridX, int gridY) const {
    for (const auto& coord : getOccupiedCoords()) {
        if (coord.first == gridX && coord.second == gridY) {
            return true;
        }
    }
    return false;
}

void Ship::draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const {
    // Źródło: cały oryginalny plik PNG
    Rectangle sourceRec = { 0.0f, 0.0f, (float)texture.width, (float)texture.height };

    if (orientation == Orientation::VERTICAL) {
        // Rysujemy prosto od góry do dołu
        Rectangle destRec = {
            (float)(boardStartX + x * cellSize),
            (float)(boardStartY + y * cellSize),
            (float)cellSize,
            (float)(size * cellSize)
        };
        Vector2 origin = { 0.0f, 0.0f };
        DrawTexturePro(texture, sourceRec, destRec, origin, 0.0f, WHITE);
    } else {
        // Przy obrocie o 90 stopni w prawo (rufa z lewej, dziób z prawej)
        Rectangle destRec = {
            (float)(boardStartX + (x + size) * cellSize),
            (float)(boardStartY + y * cellSize),
            (float)cellSize,
            (float)(size * cellSize)
        };
        Vector2 origin = { 0.0f, 0.0f };
        DrawTexturePro(texture, sourceRec, destRec, origin, 90.0f, WHITE);
    }
}