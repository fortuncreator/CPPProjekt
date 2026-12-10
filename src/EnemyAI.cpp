#include "EnemyAI.h"
#include <algorithm>

EnemyAI::EnemyAI() : rng(std::random_device{}()) {}

void EnemyAI::reset() {
    targetQueue.clear();
}

std::shared_ptr<Ship> EnemyAI::createShipByIndex(int index) const {
    switch (index) {
        case 0: return std::make_shared<StraightShip>(1);
        case 1: return std::make_shared<StraightShip>(2);
        case 2: return std::make_shared<StraightShip>(3);
        case 3: return std::make_shared<StraightShip>(4);
        case 4: return std::make_shared<StraightShip>(5);
        case 5: return std::make_shared<LShapeShip>();
        case 6: return std::make_shared<SquareShip>();
        case 7: return std::make_shared<RingShip>();
        case 8: return std::make_shared<TShapeShip>();
        default: return nullptr;
    }
}

void EnemyAI::generateFleet(Board& enemyBoard, int maxPoints) {
    // Koszty punktowe odpowiadające indeksom 0..8 (takie same jak w Loadoucie)
    const int costs[9] = { 1, 2, 3, 4, 5, 4, 4, 8, 5 };

    // Pętla bezpieczeństwa - gdyby losowe ułożenie zablokowało miejsce na planszy, losujemy od nowa
    while (true) {
        enemyBoard.clear();
        std::vector<std::shared_ptr<Ship>> fleet;
        int remaining = maxPoints;

        // 1. Dobieramy losowe statki, aż wydamy dokładnie 16 punktów
        while (remaining > 0) {
            std::vector<int> affordable;
            for (int i = 0; i < 9; ++i) {
                if (costs[i] <= remaining) {
                    affordable.push_back(i);
                }
            }

            std::uniform_int_distribution<int> dist(0, static_cast<int>(affordable.size()) - 1);
            int chosenIndex = affordable[dist(rng)];

            fleet.push_back(createShipByIndex(chosenIndex));
            remaining -= costs[chosenIndex];
        }

        // 2. Sortujemy malejąco po rozmiarze - duże statki (O, T, 5) najłatwiej zmieścić jako pierwsze
        std::sort(fleet.begin(), fleet.end(),
                  [](const std::shared_ptr<Ship>& a, const std::shared_ptr<Ship>& b) {
                      return a->getSize() > b->getSize();
                  });

        // 3. Próba losowego rozstawienia każdego statku na planszy
        std::uniform_int_distribution<int> coordDist(0, Board::SIZE - 1);
        std::uniform_int_distribution<int> oriDist(0, 1);
        bool allPlaced = true;

        for (auto& ship : fleet) {
            bool placed = false;
            for (int attempt = 0; attempt < 200; ++attempt) {
                ship->setPosition(coordDist(rng), coordDist(rng));
                ship->setOrientation(oriDist(rng) == 0 ? Orientation::VERTICAL : Orientation::HORIZONTAL);

                if (enemyBoard.placeShip(ship)) {
                    placed = true;
                    break;
                }
            }

            if (!placed) {
                allPlaced = false;
                break;
            }
        }

        if (allPlaced) {
            break; // Cała 16-punktowa flota stoi poprawnie
        }
    }
}

void EnemyAI::addNeighborsToQueue(int x, int y, const Board& playerBoard) {
    // 4 sąsiadów: góra, dół, lewo, prawo (w losowej kolejności, żeby bot nie był przewidywalny)
    std::vector<std::pair<int, int>> dirs = { {0, -1}, {0, 1}, {-1, 0}, {1, 0} };
    std::shuffle(dirs.begin(), dirs.end(), rng);

    for (const auto& dir : dirs) {
        int nx = x + dir.first;
        int ny = y + dir.second;

        if (playerBoard.isInside(nx, ny) && !playerBoard.hasBeenShot(nx, ny)) {
            // Unikamy dublowania tej samej kratki w kolejce
            bool alreadyQueued = false;
            for (const auto& queued : targetQueue) {
                if (queued.first == nx && queued.second == ny) {
                    alreadyQueued = true;
                    break;
                }
            }
            if (!alreadyQueued) {
                targetQueue.emplace_back(nx, ny);
            }
        }
    }
}

void EnemyAI::rebuildQueueFromDamagedShips(const Board& playerBoard) {
    // Przypadek brzegowy: jeśli podczas dobijania jednego statku bot zahaczył o stykający się drugi,
    // po zatopieniu pierwszego nie zapomina o tamtym uszkodzonym okręcie.
    for (const auto& ship : playerBoard.getShips()) {
        if (ship->getHits() > 0 && !ship->isSunk()) {
            for (const auto& coord : ship->getOccupiedCoords()) {
                if (playerBoard.getCellState(coord.first, coord.second) == cellState::HIT) {
                    addNeighborsToQueue(coord.first, coord.second, playerBoard);
                }
            }
        }
    }
}

bool EnemyAI::takeTurn(Board& playerBoard) {
    int targetX = -1;
    int targetY = -1;

    // 1. TRYB TARGET (Dobijanie): bierzemy najbliższy nieostrzelany cel z kolejki
    while (!targetQueue.empty()) {
        auto candidate = targetQueue.back();
        targetQueue.pop_back();

        if (!playerBoard.hasBeenShot(candidate.first, candidate.second)) {
            targetX = candidate.first;
            targetY = candidate.second;
            break;
        }
    }

    // 2. TRYB HUNT (Szukanie): kolejka pusta -> losujemy z wszystkich dostępnych pól
    if (targetX == -1) {
        std::vector<std::pair<int, int>> availableCells;
        for (int y = 0; y < Board::SIZE; ++y) {
            for (int x = 0; x < Board::SIZE; ++x) {
                if (!playerBoard.hasBeenShot(x, y)) {
                    availableCells.emplace_back(x, y);
                }
            }
        }

        if (availableCells.empty()) {
            return false; // Brak wolnych pól na planszy
        }

        std::uniform_int_distribution<int> dist(0, static_cast<int>(availableCells.size()) - 1);
        auto chosen = availableCells[dist(rng)];
        targetX = chosen.first;
        targetY = chosen.second;
    }

    // 3. Oddanie strzału i aktualizacja strategii
    bool hit = playerBoard.receiveShot(targetX, targetY);

    if (hit) {
        if (playerBoard.isShipSunkAt(targetX, targetY)) {
            // Statek poszedł na dno -> czyścimy stare sąsiedztwo i sprawdzamy, czy inny statek nie był ranny
            targetQueue.clear();
            rebuildQueueFromDamagedShips(playerBoard);
        } else {
            // Trafiony, ale wciąż pływa -> dodajemy jego sąsiadów do ostrzału
            addNeighborsToQueue(targetX, targetY, playerBoard);
        }
    }

    return hit;
}