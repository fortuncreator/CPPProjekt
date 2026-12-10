#ifndef WATERCARDS_ENEMYAI_H
#define WATERCARDS_ENEMYAI_H

#include "Board.h"
#include <vector>
#include <utility>
#include <random>
#include <memory>

class EnemyAI {
public:
    EnemyAI();

    // Czyści pamięć celów bota (wywoływane przy starcie nowej gry)
    void reset();

    // Losuje flotę za dokładnie maxPoints (16 pkt) i rozstawia ją na planszy bota
    void generateFleet(Board& enemyBoard, int maxPoints = 16);

    // Wykonuje 1 strzał na planszy gracza. Zwraca true, jeśli trafił (dodatkowy ruch)
    bool takeTurn(Board& playerBoard);

private:
    std::mt19937 rng;                              // Nowoczesny generator liczb losowych
    std::vector<std::pair<int, int>> targetQueue;  // Kolejka pól sąsiednich do dobicia statku

    std::shared_ptr<Ship> createShipByIndex(int index) const;
    void addNeighborsToQueue(int x, int y, const Board& playerBoard);
    void rebuildQueueFromDamagedShips(const Board& playerBoard);
};

#endif // WATERCARDS_ENEMYAI_H