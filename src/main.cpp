#include "raylib.h"
#include "board.h"

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "WaterCards");
    SetTargetFPS(60);

    board playerBoard;
    board enemyBoard;
    // Stałe określające pozycję i wymiary plansz na ekranie
    const int cellSize = 40;
    const int playerBoardX = 100;
    const int enemyBoardX = 780;
    const int boardsY = 120;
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
        // Na planszy wroga statki są ukryte (hideShips = true)
        enemyBoard.draw(enemyBoardX, boardsY, cellSize, true);

        EndDrawing();
    }

    // Zamknięcie kontekstu okna i zwolnienie pamięci
    CloseWindow();

    return 0;
}