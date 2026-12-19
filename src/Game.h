#ifndef WATERCARDS_GAME_H
#define WATERCARDS_GAME_H

#include "raylib.h"
#include "Board.h"
#include "Ship.h"
#include "EnemyAI.h"
#include <vector>
#include <memory>

// Stany w jakich może znajdować się gra
enum class GameState {
    MENU,
    LOADOUT,
    PLACEMENT,
    BATTLE,
    GAME_OVER
};

// Opis pojedynczego typu okrętu w Loadoucie
struct ShipOption {
    const char* name;
    int cost;
    int textureIndex;
    int count;
};

// Typy 5 kart taktycznych
enum class CardType {
    SALWA = 0,
    WYWIAD = 1,
    SONAR = 2,
    RAKIETA = 3,
    TORPEDA = 4
};

// Opis pojedynczej karty taktycznej
struct CardOption {
    CardType type;
    const char* name;
    const char* desc1;
    const char* desc2;
    bool selected;
    bool used;
};

class Game {
public:
    Game();   // Otwiera okno, ładuje tekstury i wczytuje save.txt
    ~Game();  // Zwalnia tekstury i zamyka okno

    void run(); // Główna pętla gry

private:
    // Stałe wymiarów i zasad
    static constexpr int SCREEN_WIDTH = 1280;
    static constexpr int SCREEN_HEIGHT = 720;
    static constexpr int CELL_SIZE = 40;
    static constexpr int PLAYER_BOARD_X = 100;
    static constexpr int ENEMY_BOARD_X = 780;
    static constexpr int BOARDS_Y = 120;
    static constexpr int MAX_POINTS = 16;
    static constexpr int MAX_CARDS = 3;

    // Zasoby graficzne
    Texture2D shipTextures[9]{};
    Texture2D cardTextures[5]{};

    // Obiekty gry
    Board playerBoard;
    Board enemyBoard;
    EnemyAI enemyAI;
    GameState currentState = GameState::MENU;

    // Przyciski wspólne
    Rectangle btnStart = { 540.0f, 280.0f, 200.0f, 50.0f };
    Rectangle btnLoadout = { 540.0f, 350.0f, 200.0f, 50.0f };
    Rectangle btnBackToMenu = { 50.0f, 50.0f, 140.0f, 40.0f };

    // Konfiguracja floty i kart (domyślny zestaw 16 pkt i 3 karty)
    ShipOption fleetOptions[9] = {
        { "Patrol 1x1",    1, 0, 2 },
        { "Niszczyciel 2", 2, 1, 1 },
        { "Krazownik 3",   3, 2, 1 },
        { "Lotniskowiec",  4, 3, 1 },
        { "Pancernik 5",   5, 4, 1 },
        { "Korweta L",     4, 5, 0 },
        { "Radar 2x2",     4, 6, 0 },
        { "Baza O (3x3)",  8, 7, 0 },
        { "Pancernik T",   5, 8, 0 }
    };

    CardOption cards[5] = {
        { CardType::SALWA,   "SALWA",   "Atakuje 3 pola w linii naraz.",         "Obrot celownika: R lub PPM.",          true,  false },
        { CardType::WYWIAD,  "WYWIAD",  "Odsyla raport o calej flocie wroga.",   "Dziala natychmiast (bez utraty tury).", false, false },
        { CardType::SONAR,   "SONAR",   "Skanuje obszar 3x3 (woda -> pudlo).",   "Odkrywa ksztalty bez utraty tury.",     true,  false },
        { CardType::RAKIETA, "RAKIETA", "Namierza i trafia 1 losowy cel wroga.", "Dziala natychmiast, zachowujesz ture.", true,  false },
        { CardType::TORPEDA, "TORPEDA", "Plynie przez caly wiersz/kolumne.",     "Wybucha na 1. statku (R/PPM: obrot).",  false, false }
    };

    // Zmienne rozstawiania, bitwy i statystyk
    std::vector<std::shared_ptr<Ship>> shipsToPlace;
    int currentShipIndex = 0;
    bool isPlayerTurn = true;
    float botTurnTimer = 0.0f;
    bool playerWon = false;

    int activeCardIndex = -1;
    bool cardHorizontal = true;
    bool intelActive = false;

    int wins = 0;
    int losses = 0;
    bool statsSaved = false;

    // Ekrany gry (każdy stan w osobnej, przejrzystej metodzie)
    void drawMenu();
    void drawLoadout();
    void drawPlacement();
    void drawBattle();
    void drawGameOver();

    // Metody pomocnicze
    bool drawButton(Rectangle bounds, const char* text, int fontSize, Color baseColor, Color hoverColor, Color textColor) const;
    std::shared_ptr<Ship> createShipByIndex(int index) const;
    void randomizePlacement();
    void startBattle();
    void saveGameData(const char* filename) const;
    void loadGameData(const char* filename);
};

#endif // WATERCARDS_GAME_H