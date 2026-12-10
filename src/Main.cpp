#include "raylib.h"
#include "Board.h"
#include "Ship.h"
#include "EnemyAI.h"
#include <memory>

// Stany w jakich może znajdować się aplikacja
enum class GameState {
    MENU,       // Menu główne (przyciski START, LOADOUT, EXIT)
    LOADOUT,    // Wybór floty za punkty (i później kart)
    PLACEMENT,  // Rozstawianie wybranych statków na planszy
    BATTLE,      // Właściwa bitwa
    GAME_OVER,
};

// Opis pojedynczego typu okrętu dostępnego w ekranie Loadout
struct ShipOption {
    const char* name;   // Nazwa wyświetlana na kafelku
    int cost;           // Koszt w punktach (= liczba zajmowanych kratek)
    int textureIndex;   // Indeks w tablicy shipTextures (0..8)
    int count;          // Ile sztuk gracz wybrał do swojej floty
};

// Rysuje prostokątny przycisk z tekstem i zwraca true, gdy gracz go kliknie
bool DrawButton(Rectangle bounds, const char* text, int fontSize, Color baseColor, Color hoverColor, Color textColor) {
    Vector2 mousePos = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mousePos, bounds);

    // Rysowanie tła przycisku (zmienia odcień po najechaniu kursorem)
    DrawRectangleRec(bounds, hovered ? hoverColor : baseColor);
    DrawRectangleLinesEx(bounds, 2.0f, DARKGRAY);

    // Wycentrowanie tekstu wewnątrz przycisku
    int textWidth = MeasureText(text, fontSize);
    int textX = static_cast<int>(bounds.x + (bounds.width - textWidth) / 2);
    int textY = static_cast<int>(bounds.y + (bounds.height - fontSize) / 2);
    DrawText(text, textX, textY, fontSize, textColor);

    // Reakcja na kliknięcie lewym przyciskiem myszy
    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Tworzy konkretny obiekt statku na podstawie indeksu z fleetOptions (0..8)
std::shared_ptr<Ship> createShipByIndex(int index) {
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

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "WaterCards");
    // Wczytanie tekstur okrętów (indeks 0 to 1-masztowiec, indeks 4 to 5-masztowiec)
    Texture2D shipTextures[9];
    shipTextures[0] = LoadTexture("assets/ship1.png");
    shipTextures[1] = LoadTexture("assets/ship2.png");
    shipTextures[2] = LoadTexture("assets/ship3.png");
    shipTextures[3] = LoadTexture("assets/ship4.png");
    shipTextures[4] = LoadTexture("assets/ship5.png");
    shipTextures[5] = LoadTexture("assets/shipL.png");
    shipTextures[6] = LoadTexture("assets/ship2x2.png");
    shipTextures[7] = LoadTexture("assets/shipO.png");
    shipTextures[8] = LoadTexture("assets/shipT.png");
    SetTargetFPS(60);

    Board playerBoard;
    Board enemyBoard;
    // Stałe określające pozycję i wymiary plansz na ekranie
    const int cellSize = 40;
    const int playerBoardX = 100;
    const int enemyBoardX = 780;
    const int boardsY = 120;

    // Aktualny stan gry na start
    GameState currentState = GameState::MENU;

    // Wymiary i pozycje przycisków w menu głównym (na środku ekranu 1280x720)
    Rectangle btnStart = { 540.0f, 280.0f, 200.0f, 50.0f };
    Rectangle btnLoadout = { 540.0f, 350.0f, 200.0f, 50.0f };
    Rectangle btnBackFromLoadout = { 50.0f, 50.0f, 140.0f, 40.0f };

    const int MAX_POINTS = 16;

    // 9 dostępnych jednostek (domyślnie wybrany klasyczny zestaw: 5+4+3+2+1+1 = 16 pkt)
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

    std::vector<std::shared_ptr<Ship>> shipsToPlace; // Lista okrętów czekających na postawienie
    int currentShipIndex = 0;                        // Indeks aktualnie trzymanego statku

    EnemyAI enemyAI;
    bool isPlayerTurn = true;
    float botTurnTimer = 0.0f; // Małe opóźnienie, żeby gracz widział kolejne strzały bota
    bool playerWon = false;

    // Główna pętla gry – działa dopóki nie zamkniesz okna (np. X lub klawisz ESC)
    while (!WindowShouldClose()) {
        // TODO: tutaj w przyszłości będziemy liczyć logikę, ruchy myszki, tury

        // TODO: sekcja rysowania grafiki na ekranie
        BeginDrawing();
        ClearBackground({ 30, 80, 140, 255 });

        switch (currentState) {
            case GameState::MENU: {
                DrawText("WATER CARDS", 480, 160, 48, BLACK);

                // Sprawdzamy, czy flota z Loadoutu ma dokładnie 16 punktów
                int usedPoints = 0;
                for (int i = 0; i < 9; ++i) {
                    usedPoints += fleetOptions[i].count * fleetOptions[i].cost;
                }
                bool fleetReady = (usedPoints == MAX_POINTS);

                Color startBg = fleetReady ? LIGHTGRAY : Color{ 160, 160, 160, 140 };
                if (DrawButton(btnStart, "START", 24, startBg, fleetReady ? GRAY : startBg, fleetReady ? BLACK : DARKGRAY)) {
                    if (fleetReady) {
                        playerBoard.clear();
                        enemyBoard.clear();
                        shipsToPlace.clear();
                        currentShipIndex = 0;

                        // Budujemy kolejkę statków od największych/nieregularnych w dół (wygodniej się układa)
                        for (int i = 8; i >= 0; --i) {
                            for (int c = 0; c < fleetOptions[i].count; ++c) {
                                shipsToPlace.push_back(createShipByIndex(i));
                            }
                        }

                        currentState = GameState::PLACEMENT;
                    }
                }

                if (!fleetReady) {
                    DrawText(TextFormat("Ustaw dokladnie %d pkt w LOADOUT! (masz: %d)", MAX_POINTS, usedPoints),
                             435, 240, 20, GOLD);
                }

                if (DrawButton(btnLoadout, "LOADOUT", 24, LIGHTGRAY, GRAY, BLACK)) {
                    currentState = GameState::LOADOUT;
                }
                break;
            }

            case GameState::LOADOUT: {
                DrawText("FLEET LOADOUT", 490, 45, 36, WHITE);

                if (DrawButton(btnBackFromLoadout, "< MENU", 20, LIGHTGRAY, GRAY, BLACK)) {
                    currentState = GameState::MENU;
                }

                // 1. Zliczamy aktualnie wydane punkty
                int usedPoints = 0;
                for (int i = 0; i < 9; ++i) {
                    usedPoints += fleetOptions[i].count * fleetOptions[i].cost;
                }

                // 2. Rysujemy siatkę 3x3 kafelków wyboru jednostek po lewej stronie
                for (int i = 0; i < 9; ++i) {
                    int col = i % 3;
                    int row = i / 3;
                    float cardX = 60.0f + col * 260.0f;
                    float cardY = 130.0f + row * 170.0f;

                    // Tło karty jednostki
                    DrawRectangle(static_cast<int>(cardX), static_cast<int>(cardY), 240, 150, { 235, 240, 248, 255 });
                    DrawRectangleLines(static_cast<int>(cardX), static_cast<int>(cardY), 240, 150, WHITE);

                    // Nazwa i koszt punktowy
                    DrawText(TextFormat("%s (%d pkt)", fleetOptions[i].name, fleetOptions[i].cost),
                    static_cast<int>(cardX + 10), static_cast<int>(cardY + 12), 16, BLACK);

                    // Biały kwadrat pod podgląd statku (maskuje białe krawędzie tekstur)
                    DrawRectangle(static_cast<int>(cardX + 15), static_cast<int>(cardY + 45), 75, 75, WHITE);
                    DrawRectangleLines(static_cast<int>(cardX + 15), static_cast<int>(cardY + 45), 75, 75, WHITE);

                    // Skalowanie proporcjonalne miniatury statku, żeby zmieściła się w polu 65x65
                    Texture2D tex = shipTextures[fleetOptions[i].textureIndex];
                    float scaleX = 65.0f / static_cast<float>(tex.width);
                    float scaleY = 65.0f / static_cast<float>(tex.height);
                    float scale = (scaleX < scaleY) ? scaleX : scaleY;
                    float drawW = tex.width * scale;
                    float drawH = tex.height * scale;

                    Rectangle src = { 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) };
                    Rectangle dst = {
                        cardX + 15.0f + (75.0f - drawW) / 2.0f,
                        cardY + 45.0f + (75.0f - drawH) / 2.0f,
                        drawW,
                        drawH
                    };
                    DrawTexturePro(tex, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);

                    // Przyciski [-] oraz [+] i licznik sztuk
                    Rectangle btnMinus = { cardX + 108.0f, cardY + 65.0f, 34.0f, 34.0f };
                    Rectangle btnPlus  = { cardX + 188.0f, cardY + 65.0f, 34.0f, 34.0f };

                    if (DrawButton(btnMinus, "-", 22, LIGHTGRAY, GRAY, BLACK)) {
                        if (fleetOptions[i].count > 0) {
                            fleetOptions[i].count--;
                        }
                    }

                    DrawText(TextFormat("%d", fleetOptions[i].count),
                             static_cast<int>(cardX + 158), static_cast<int>(cardY + 71), 24, BLACK);

                    // Przycisk [+] aktywny tylko, jeśli stać nas na statek w budżecie
                    bool canAfford = (usedPoints + fleetOptions[i].cost <= MAX_POINTS);
                    Color plusBg = canAfford ? LIGHTGRAY : Color{ 200, 200, 200, 120 };
                    if (DrawButton(btnPlus, "+", 22, plusBg, canAfford ? GRAY : plusBg, canAfford ? BLACK : GRAY)) {
                        if (canAfford) {
                            fleetOptions[i].count++;
                        }
                    }
                }

                // 3. Prawy panel: podsumowanie budżetu i miejsce na karty
                DrawRectangle(860, 130, 360, 490, { 20, 55, 100, 255 });
                DrawRectangleLines(860, 130, 360, 490, WHITE);

                DrawText("BUDZET FLOTY", 940, 155, 24, WHITE);
                Color pointsColor = (usedPoints == MAX_POINTS) ? GREEN : GOLD;
                DrawText(TextFormat("%d / %d pkt", usedPoints, MAX_POINTS), 955, 195, 36, pointsColor);

                if (usedPoints < MAX_POINTS) {
                    DrawText(TextFormat("Pozostalo do wydania: %d pkt", MAX_POINTS - usedPoints), 895, 245, 18, LIGHTGRAY);
                } else {
                    DrawText("Flota gotowa do walki!", 925, 245, 20, GREEN);
                }

                // Przycisk czyszczenia wyboru
                if (DrawButton({ 920.0f, 290.0f, 240.0f, 40.0f }, "WYCZYSC FLOTE", 18, LIGHTGRAY, GRAY, BLACK)) {
                    for (int i = 0; i < 9; ++i) fleetOptions[i].count = 0;
                }

                // Rezerwacja miejsca na przyszły system 3 kart
                DrawLine(880, 360, 1200, 360, GRAY);
                DrawText("KARTY TAKTYCZNE (0/3)", 915, 385, 20, LIGHTGRAY);
                DrawText("Dostepne w kolejnym kroku", 915, 425, 18, GRAY);
                break;
            }

            case GameState::PLACEMENT: {
                DrawText("ROZSTAW SWOJA FLOTE", 450, 45, 34, BLACK);

                if (DrawButton(btnBackFromLoadout, "< MENU", 20, LIGHTGRAY, GRAY, BLACK)) {
                    currentState = GameState::MENU;
                }


                // 1. Rysujemy planszę gracza i statki, które już zdążył postawić
                playerBoard.draw(playerBoardX, boardsY, cellSize, false);
                for (const auto& ship : playerBoard.getShips()) {
                    Texture2D texture = shipTextures[ship->getTextureIndex()];
                    ship->draw(playerBoardX, boardsY, cellSize, texture);
                }

                // 2. Obsługa aktualnie trzymanego statku
                if (currentShipIndex < static_cast<int>(shipsToPlace.size())) {
                    auto& currentShip = shipsToPlace[currentShipIndex];

                    // Obrót klawiszem R lub prawym przyciskiem myszy
                    if (IsKeyPressed(KEY_R) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                        currentShip->rotate();
                    }

                    // Sprawdzamy, czy kursor znajduje się wewnątrz lewej planszy
                    int mouseX = GetMouseX();
                    int mouseY = GetMouseY();
                    bool mouseOnBoard = (mouseX >= playerBoardX && mouseX < playerBoardX + Board::SIZE * cellSize &&
                                         mouseY >= boardsY && mouseY < boardsY + Board::SIZE * cellSize);

                    if (mouseOnBoard) {
                        int gridX = (mouseX - playerBoardX) / cellSize;
                        int gridY = (mouseY - boardsY) / cellSize;

                        currentShip->setPosition(gridX, gridY);
                        bool valid = playerBoard.canPlaceShip(currentShip);

                        // Podgląd tekstury statku pod kursorem
                        Texture2D previewTex = shipTextures[currentShip->getTextureIndex()];
                        currentShip->draw(playerBoardX, boardsY, cellSize, previewTex);

                        // Zielone (OK) lub czerwone (kolizja / poza planszą) podświetlenie zajmowanych pól
                        Color highlight = valid ? Fade(GREEN, 0.35f) : Fade(RED, 0.45f);
                        for (const auto& coord : currentShip->getOccupiedCoords()) {
                            int cx = playerBoardX + coord.first * cellSize;
                            int cy = boardsY + coord.second * cellSize;
                            DrawRectangle(cx, cy, cellSize, cellSize, highlight);
                        }

                        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && valid) {
                            playerBoard.placeShip(currentShip);
                            currentShipIndex++;

                            // Jeśli postawiliśmy ostatni statek -> losujemy flotę bota i zaczynamy bitwę!
                            if (currentShipIndex >= static_cast<int>(shipsToPlace.size())) {
                                enemyAI.reset();
                                enemyAI.generateFleet(enemyBoard, MAX_POINTS);
                                isPlayerTurn = true;
                                botTurnTimer = 0.0f;
                                currentState = GameState::BATTLE;
                            }
                        }
                    }
                }

                // 3. Prawy panel z instrukcją i przyciskiem resetu rozstawienia
                DrawRectangle(640, 120, 480, 400, { 20, 55, 100, 255 });
                DrawRectangleLines(640, 120, 480, 400, WHITE);

                DrawText("INSTRUKCJA", 790, 150, 26, WHITE);
                DrawText(TextFormat("Pozostalo statkow: %d / %d",
                         static_cast<int>(shipsToPlace.size()) - currentShipIndex,
                         static_cast<int>(shipsToPlace.size())),
                         680, 210, 22, GOLD);

                DrawText("- Najedz myszka na plansze", 680, 270, 20, LIGHTGRAY);
                DrawText("- LPM: Postaw statek", 680, 305, 20, LIGHTGRAY);
                DrawText("- PPM lub klawisz R: Obroc statek", 680, 340, 20, LIGHTGRAY);

                if (DrawButton({ 740.0f, 420.0f, 280.0f, 45.0f }, "WYCZYSC PLANSZE", 20, LIGHTGRAY, GRAY, BLACK)) {
                    playerBoard.clear();
                    currentShipIndex = 0;
                }
                break;
            }

            case GameState::BATTLE: {
                if (DrawButton(btnBackFromLoadout, "< MENU", 20, LIGHTGRAY, GRAY, BLACK)) {
                    currentState = GameState::MENU;
                }

                DrawText("YOU", playerBoardX + 160, 70, 30, WHITE);
                DrawText("ENEMY", enemyBoardX + 140, 70, 30, { 255, 110, 110, 255 });

                // Wskaźnik czyja tura na środku ekranu
                if (isPlayerTurn) {
                    DrawText("=>", 615, 290, 44, GREEN);
                    DrawText("TWOJA TURA", 575, 345, 20, GREEN);
                } else {
                    DrawText("<=", 615, 290, 44, { 255, 110, 110, 255 });
                    DrawText("TURA WROGA", 575, 345, 20, { 255, 110, 110, 255 });
                }

                // 1. Rysowanie planszy gracza + statków + czerwonych trafień X na wierzchu
                playerBoard.draw(playerBoardX, boardsY, cellSize, false);
                for (const auto& ship : playerBoard.getShips()) {
                    Texture2D texture = shipTextures[ship->getTextureIndex()];
                    ship->draw(playerBoardX, boardsY, cellSize, texture);
                }
                playerBoard.drawHitOverlays(playerBoardX, boardsY, cellSize);

                // 2. Rysowanie planszy wroga (pokazujemy tekstury tylko zatopionych statków!)
                enemyBoard.draw(enemyBoardX, boardsY, cellSize, true);
                for (const auto& ship : enemyBoard.getShips()) {
                    if (ship->isSunk()) {
                        Texture2D texture = shipTextures[ship->getTextureIndex()];
                        ship->draw(enemyBoardX, boardsY, cellSize, texture);
                    }
                }
                enemyBoard.drawHitOverlays(enemyBoardX, boardsY, cellSize);

                // 3. Logika tury gracza (kliknięcie na planszy wroga)
                if (isPlayerTurn) {
                    int mouseX = GetMouseX();
                    int mouseY = GetMouseY();
                    bool mouseOnEnemy = (mouseX >= enemyBoardX && mouseX < enemyBoardX + Board::SIZE * cellSize &&
                                         mouseY >= boardsY && mouseY < boardsY + Board::SIZE * cellSize);

                    if (mouseOnEnemy) {
                        int gx = (mouseX - enemyBoardX) / cellSize;
                        int gy = (mouseY - boardsY) / cellSize;

                        if (!enemyBoard.hasBeenShot(gx, gy)) {
                            // Celownik pod kursorem
                            DrawRectangle(enemyBoardX + gx * cellSize, boardsY + gy * cellSize,
                                          cellSize, cellSize, Fade(GOLD, 0.4f));

                            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                                bool hit = enemyBoard.receiveShot(gx, gy);
                                if (enemyBoard.allShipsSunk()) {
                                    playerWon = true;
                                    currentState = GameState::GAME_OVER;
                                } else if (!hit) {
                                    // Pudło oddaje turę botowi (trafienie daje kolejny strzał)
                                    isPlayerTurn = false;
                                    botTurnTimer = 0.55f;
                                }
                            }
                        }
                    }
                } else {
                    // 4. Logika tury bota (z opóźnieniem 0.55s na strzał, żeby było widać jego ruchy)
                    botTurnTimer -= GetFrameTime();
                    if (botTurnTimer <= 0.0f) {
                        bool hit = enemyAI.takeTurn(playerBoard);
                        if (playerBoard.allShipsSunk()) {
                            playerWon = false;
                            currentState = GameState::GAME_OVER;
                        } else if (hit) {
                            // Bot trafił -> strzela dalej w trybie dobijania po kolejnej pauzie
                            botTurnTimer = 0.55f;
                        } else {
                            // Bot spudłował -> wraca tura gracza
                            isPlayerTurn = true;
                        }
                    }
                }
                break;
            }

            case GameState::GAME_OVER: {
                DrawText(playerWon ? "ZWYCIESTWO!" : "PORAZKA!",
                         playerWon ? 500 : 535, 35, 44, playerWon ? GREEN : RED);

                // Pokazujemy obie plansze i odsłaniamy całą flotę wroga, żeby było widać jak stał
                playerBoard.draw(playerBoardX, boardsY, cellSize, false);
                for (const auto& ship : playerBoard.getShips()) {
                    ship->draw(playerBoardX, boardsY, cellSize, shipTextures[ship->getTextureIndex()]);
                }
                playerBoard.drawHitOverlays(playerBoardX, boardsY, cellSize);

                enemyBoard.draw(enemyBoardX, boardsY, cellSize, false);
                for (const auto& ship : enemyBoard.getShips()) {
                    ship->draw(enemyBoardX, boardsY, cellSize, shipTextures[ship->getTextureIndex()]);
                }
                enemyBoard.drawHitOverlays(enemyBoardX, boardsY, cellSize);

                if (DrawButton({ 520.0f, 570.0f, 240.0f, 50.0f }, "POWROT DO MENU", 22, LIGHTGRAY, GRAY, BLACK)) {
                    currentState = GameState::MENU;
                }
                break;
            }

            default:
                break;
        }

        EndDrawing();
    }

    // Zwolnienie tekstur z pamięci karty graficznej
    for (int i = 0; i < 9; ++i) {
        UnloadTexture(shipTextures[i]);
    }
    // Zamknięcie kontekstu okna i zwolnienie pamięci
    CloseWindow();

    return 0;
}