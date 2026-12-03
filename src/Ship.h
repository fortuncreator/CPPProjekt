#ifndef WATERCARDS_SHIP_H
#define WATERCARDS_SHIP_H

#include "raylib.h"
#include <vector>
#include <utility>

enum class Orientation
{
    VERTICAL,
    HORIZONTAL
};

class Ship
{
public:

    // Konstruktor: ustala rozmiar (od 1 do 5) oraz początkową pozycję i zwrot
    Ship(int startX = 0, int startY = 0, Orientation orientation = Orientation::VERTICAL);
    virtual ~Ship() = default;

    // Getery (metody stałe - const)
    virtual int getSize() const = 0;
    virtual int getTextureIndex() const = 0;
    int getX() const;
    int getY() const;
    Orientation getOrientation() const;int getHits() const;

    // Metody modyfikujące położenie
    void setPosition(int x, int y);
    void setOrientation(Orientation newOrientation);
    void rotate(); // Zmienia orientację na przeciwną

    // Logika walki
    void hit();             // Zwiększa liczbę trafień w ten statek
    bool isSunk() const;    // Czy zatopiony (hits >= size)

    // Sprawdza, czy pole (gridX, gridY) należy do tego statku
    bool occupies(int gridX, int gridY) const;

    // Zwraca listę wszystkich pól (x, y) zajmowanych przez ten statek
    virtual std::vector<std::pair<int, int>> getOccupiedCoords() const = 0;

    // Rysowanie statku na ekranie za pomocą wczytanej tekstury
    virtual void draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const;

protected:
    int x;                      // Pozycja X lewego/górnego kafelka (0-9)
    int y;                      // Pozycja Y lewego/górnego kafelka (0-9)
    Orientation orientation;    // Pion lub poziom
    int hits;                   // Ile masztów zostało już trafionych

};

class StraightShip : public Ship {
public:
    StraightShip(int size, int startX = 0, int startY = 0, Orientation orientation = Orientation::VERTICAL);

    int getSize() const override;
    int getTextureIndex() const override;
    std::vector<std::pair<int, int>> getOccupiedCoords() const override;

private:
    int size;
};

class LShapeShip : public Ship {
public:
    LShapeShip(int startX = 0, int startY = 0, Orientation orientation = Orientation::VERTICAL);

    int getSize() const override;
    int getTextureIndex() const override;
    std::vector<std::pair<int, int>> getOccupiedCoords() const override;
    void draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const override;
};

class SquareShip : public Ship {
public:
    SquareShip(int startX = 0, int startY = 0, Orientation orientation = Orientation::VERTICAL);

    int getSize() const override;
    int getTextureIndex() const override;
    std::vector<std::pair<int, int>> getOccupiedCoords() const override;
    void draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const override;
};

class RingShip : public Ship {
public:
    RingShip(int startX = 0, int startY = 0, Orientation orientation = Orientation::VERTICAL);

    int getSize() const override;
    int getTextureIndex() const override;
    std::vector<std::pair<int, int>> getOccupiedCoords() const override;
    void draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const override;
};

class TShapeShip : public Ship {
public:
    TShapeShip(int startX = 0, int startY = 0, Orientation orientation = Orientation::VERTICAL);

    int getSize() const override;
    int getTextureIndex() const override;
    std::vector<std::pair<int, int>> getOccupiedCoords() const override;
    void draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const override;
};

#endif //WATERCARDS_SHIP_H
