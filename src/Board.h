#ifndef WATERCARDS_BOARD_H
#define WATERCARDS_BOARD_H
#include "Cell.h"
#include <vector>
#include "Ship.h"
#include <memory>

class Board {
public:
    static const int SIZE = 10;
    Board(); // konstruktor przygotowujacy pusta plansze
    cellState getCellState(int x, int y) const; // metoda do sprawdzania co jest na danym polu
    bool receiveShot(int x, int y); // metoda wykonujaca strzal - true jesli trafiono statek
    bool isInside(int x, int y) const; // metoda pomocnicza sprawdza czy wspolrzedne mieszcza sie w planszy
    // Sprawdza, czy dany statek można legalnie postawić (granice + brak kolizji)
    bool canPlaceShip(const std::shared_ptr<Ship>& ship) const;
    // Stawia statek na planszy: nanosi go na siatkę i dodaje do wektora ships
    bool placeShip(std::shared_ptr<Ship> ship);
    // Sprawdza warunek zwycięstwa: true, jeśli wszystkie postawione statki poszły na dno
    bool allShipsSunk() const;
    // Zwraca listę statków (potrzebne np. do rysowania ich tekstur)
    const std::vector<std::shared_ptr<Ship>>& getShips() const;
    void draw(int startX, int startY, int cellSize, bool hideShips) const;
    void clear(); // Czyści siatkę do samej wody i usuwa statki
    bool hasBeenShot(int x, int y) const;            // Czy pole to już HIT lub MISS
    bool isShipSunkAt(int x, int y) const;           // Czy na tym polu stoi zatopiony statek
    void drawHitOverlays(int startX, int startY, int cellSize) const; // Czerwone X na wierzchu statków
    void scanCell(int x, int y);  // Dla Sonaru i Torpedy: zamienia pustą WATER na MISS
    bool hitRandomShipCell();     // Dla Rakiety: trafia 1 losowe nietrafione pole statku
private:
    // Dwuwymiarowa siatka pól przechowująca aktualne stany (WATER, SHIP, MISS, HIT)
    std::vector<std::vector<cellState>> grid;
    // Wektor przechowujący obiekty okrętów należących do tej planszy
    std::vector<std::shared_ptr<Ship>> ships;

};

#endif //WATERCARDS_BOARD_H
