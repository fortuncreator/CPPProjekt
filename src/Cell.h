#ifndef WATERCARDS_CELL_H
#define WATERCARDS_CELL_H

enum class cellState {
  WATER, // nieodkryta woda
  SHIP, // jeszcze nietrafiony statek
  MISS, // pudlo
  HIT // trafiony statek
};

#endif //WATERCARDS_CELL_H