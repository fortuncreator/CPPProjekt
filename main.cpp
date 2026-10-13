#include "raylib.h"

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    // Inicjalizacja okna: szerokość, wysokość oraz tytuł paska
    InitWindow(screenWidth, screenHeight, "WaterCards");

    // Ustawienie stałego limitu klatek (60 FPS)
    SetTargetFPS(60);

    // Główna pętla gry – działa dopóki nie zamkniesz okna (np. X lub klawisz ESC)
    while (!WindowShouldClose()) {
        // 1. UPDATE: tutaj w przyszłości będziemy liczyć logikę, ruchy myszki, tury

        // 2. DRAW: sekcja rysowania grafiki na ekranie
        BeginDrawing();

        ClearBackground(RAYWHITE); // Czyści poprzednią klatkę kolorem tła

        EndDrawing();
    }

    // Zamknięcie kontekstu okna i zwolnienie pamięci
    CloseWindow();

    return 0;
}