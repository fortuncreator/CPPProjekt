#ifndef WATERCARDS_BOARD_H
#define WATERCARDS_BOARD_H
#include "cell.h"
#include <vector>


class board {
    public:
        static const int SIZE = 10;

        board(); // konstruktor przygotowujacy pusta plansze

        cellState getCellState(int x, int y) const; // metoda do sprawdzania co jest na danym polu

        bool receiveShot(int x, int y); // metoda wykonujaca strzal - true jesli trafiono statek

        bool isInside(int x, int y) const; // metoda pomocnicza sprawdza czy wspolrzedne mieszcza sie w planszy

        void draw(int startX, int startY, int cellSize, bool hideShips) const;

    private:
        std::vector<std::vector<cellState>> grid;

};

#endif //WATERCARDS_BOARD_H
