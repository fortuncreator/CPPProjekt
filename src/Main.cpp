#include "raylib.h"
#include "Board.h"
#include "Ship.h"

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "WaterCards");
    // Wczytanie tekstur okrętów (indeks 0 to 1-masztowiec, indeks 4 to 5-masztowiec)
    Texture2D shipTextures[5];
    shipTextures[0] = LoadTexture("assets/ship1.png");
    shipTextures[1] = LoadTexture("assets/ship2.png");
    shipTextures[2] = LoadTexture("assets/ship3.png");
    shipTextures[3] = LoadTexture("assets/ship4.png");
    shipTextures[4] = LoadTexture("assets/ship5.png");
    SetTargetFPS(60);

    Board playerBoard;
    Board enemyBoard;
    // Stałe określające pozycję i wymiary plansz na ekranie
    const int cellSize = 40;
    const int playerBoardX = 100;
    const int enemyBoardX = 780;
    const int boardsY = 120;
    // Testowe rozstawienie floty gracza (sprawdzamy czy placeShip i kolizje działają)
    playerBoard.placeShip(Ship(5, 0, 0, Orientation::VERTICAL));   // 5-masztowiec pionowo od (0, 0)
    playerBoard.placeShip(Ship(3, 3, 2, Orientation::HORIZONTAL)); // 3-masztowiec poziomo od (3, 2)
    playerBoard.placeShip(Ship(2, 7, 5, Orientation::VERTICAL));   // 2-masztowiec pionowo od (7, 5)
    playerBoard.placeShip(Ship(1, 5, 8, Orientation::VERTICAL));   // 1-masztowiec na (5, 8)
    // Główna pętla gry – działa dopóki nie zamkniesz okna (np. X lub klawisz ESC)
    while (!WindowShouldClose()) {
        // TODO: tutaj w przyszłości będziemy liczyć logikę, ruchy myszki, tury

        // TODO: sekcja rysowania grafiki na ekranie
        BeginDrawing();
        ClearBackground(RAYWHITE); // Czyści poprzednią klatkę kolorem tła

        DrawText("YOU", playerBoardX + 160, 70, 30, DARKGRAY);
        DrawText("ENEMY", enemyBoardX + 140, 70, 30, DARKGRAY);
        // Strzałka na środku wskazująca czyja tura
        DrawText("=>", 620, 300, 40, MAROON);

        // Rysujemy plansze:
        // Gracz widzi swoje statki (hideShips = false)
        playerBoard.draw(playerBoardX, boardsY, cellSize, false);

        // Rysujemy tekstury statków gracza na jego planszy
        for (const auto& ship : playerBoard.getShips()) {
            // ship.getSize() - 1, bo rozmiary są 1-5, a indeksy tablicy 0-4
            Texture2D texture = shipTextures[ship.getSize() - 1];
            ship.draw(playerBoardX, boardsY, cellSize, texture);
        }
        // Na planszy wroga statki są ukryte (hideShips = true)
        enemyBoard.draw(enemyBoardX, boardsY, cellSize, true);

        EndDrawing();
    }

    // Zwolnienie tekstur z pamięci karty graficznej
    for (int i = 0; i < 5; ++i) {
        UnloadTexture(shipTextures[i]);
    }
    // Zamknięcie kontekstu okna i zwolnienie pamięci
    CloseWindow();

    return 0;
}