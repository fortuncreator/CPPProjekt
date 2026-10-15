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
        Ship(int size, int startX = 0, int startY = 0, Orientation orientation = Orientation::VERTICAL);

        // Getery (metody stałe - const)
        int getSize() const;
        int getX() const;
        int getY() const;
        Orientation getOrientation() const;
        int getHits() const;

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
        std::vector<std::pair<int, int>> getOccupiedCoords() const;

        // Rysowanie statku na ekranie za pomocą wczytanej tekstury
        void draw(int boardStartX, int boardStartY, int cellSize, Texture2D texture) const;

    private:

        int size;                   // Długość statku w kratkach (1-5)
        int x;                      // Pozycja X lewego/górnego kafelka (0-9)
        int y;                      // Pozycja Y lewego/górnego kafelka (0-9)
        Orientation orientation;    // Pion lub poziom
        int hits;                   // Ile masztów zostało już trafionych

};


#endif //WATERCARDS_SHIP_H
