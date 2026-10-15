#ifndef WATERCARDS_BOARD_H
#define WATERCARDS_BOARD_H
#include "Cell.h"
#include <vector>
#include "Ship.h"

class Board {
    public:

        static const int SIZE = 10;

        Board(); // konstruktor przygotowujacy pusta plansze

        cellState getCellState(int x, int y) const; // metoda do sprawdzania co jest na danym polu

        bool receiveShot(int x, int y); // metoda wykonujaca strzal - true jesli trafiono statek

        bool isInside(int x, int y) const; // metoda pomocnicza sprawdza czy wspolrzedne mieszcza sie w planszy

        // Sprawdza, czy dany statek można legalnie postawić (granice + brak kolizji)
        bool canPlaceShip(const Ship& ship) const;

        // Stawia statek na planszy: nanosi go na siatkę i dodaje do wektora ships
        bool placeShip(const Ship& ship);

        // Sprawdza warunek zwycięstwa: true, jeśli wszystkie postawione statki poszły na dno
        bool allShipsSunk() const;

        // Zwraca listę statków (potrzebne np. do rysowania ich tekstur)
        const std::vector<Ship>& getShips() const;

        void draw(int startX, int startY, int cellSize, bool hideShips) const;

    private:
        // Dwuwymiarowa siatka pól przechowująca aktualne stany (WATER, SHIP, MISS, HIT)
        std::vector<std::vector<cellState>> grid;
        // Wektor przechowujący obiekty okrętów należących do tej planszy
        std::vector<Ship> ships;

};

#endif //WATERCARDS_BOARD_H
