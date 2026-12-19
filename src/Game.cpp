#include "Game.h"
#include <fstream>

// ============================================================================
// KONSTRUKTOR, DESTRUKTOR I GŁÓWNA PĘTLA
// ============================================================================

Game::Game() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "WaterCards");
    SetTargetFPS(60);

    // Wczytanie tekstur 9 statków
    shipTextures[0] = LoadTexture("assets/ship1.png");
    shipTextures[1] = LoadTexture("assets/ship2.png");
    shipTextures[2] = LoadTexture("assets/ship3.png");
    shipTextures[3] = LoadTexture("assets/ship4.png");
    shipTextures[4] = LoadTexture("assets/ship5.png");
    shipTextures[5] = LoadTexture("assets/shipL.png");
    shipTextures[6] = LoadTexture("assets/ship2x2.png");
    shipTextures[7] = LoadTexture("assets/shipO.png");
    shipTextures[8] = LoadTexture("assets/shipT.png");

    // Wczytanie tekstur 5 kart taktycznych
    cardTextures[0] = LoadTexture("assets/salwa.png");
    cardTextures[1] = LoadTexture("assets/wywiad.png");
    cardTextures[2] = LoadTexture("assets/sonar.png");
    cardTextures[3] = LoadTexture("assets/rakieta.png");
    cardTextures[4] = LoadTexture("assets/torpeda.png");

    // Wczytanie zapisanych statystyk, floty i kart (jeśli plik istnieje)
    loadGameData("save.txt");
}

Game::~Game() {
    for (int i = 0; i < 9; ++i) {
        UnloadTexture(shipTextures[i]);
    }
    for (int i = 0; i < 5; ++i) {
        UnloadTexture(cardTextures[i]);
    }
    CloseWindow();
}

void Game::run() {
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground({ 30, 80, 140, 255 });

        switch (currentState) {
            case GameState::MENU:      drawMenu();      break;
            case GameState::LOADOUT:   drawLoadout();   break;
            case GameState::PLACEMENT: drawPlacement(); break;
            case GameState::BATTLE:    drawBattle();    break;
            case GameState::GAME_OVER: drawGameOver();  break;
        }

        EndDrawing();
    }
}

// ============================================================================
// METODY POMOCNICZE (UI, FABRYKA STATKÓW, LOSOWANIE, ZAPIS/ODCZYT)
// ============================================================================

bool Game::drawButton(Rectangle bounds, const char* text, int fontSize, Color baseColor, Color hoverColor, Color textColor) const {
    Vector2 mousePos = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mousePos, bounds);

    DrawRectangleRec(bounds, hovered ? hoverColor : baseColor);
    DrawRectangleLinesEx(bounds, 2.0f, DARKGRAY);

    int textWidth = MeasureText(text, fontSize);
    int textX = static_cast<int>(bounds.x + (bounds.width - textWidth) / 2);
    int textY = static_cast<int>(bounds.y + (bounds.height - fontSize) / 2);
    DrawText(text, textX, textY, fontSize, textColor);

    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

std::shared_ptr<Ship> Game::createShipByIndex(int index) const {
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

void Game::randomizePlacement() {
    for (int fullRetry = 0; fullRetry < 50; ++fullRetry) {
        playerBoard.clear();
        bool allPlaced = true;

        for (auto& ship : shipsToPlace) {
            bool placed = false;
            for (int attempt = 0; attempt < 200; ++attempt) {
                int rx = GetRandomValue(0, Board::SIZE - 1);
                int ry = GetRandomValue(0, Board::SIZE - 1);
                Orientation ori = (GetRandomValue(0, 1) == 0) ? Orientation::VERTICAL : Orientation::HORIZONTAL;

                ship->setPosition(rx, ry);
                ship->setOrientation(ori);

                if (playerBoard.placeShip(ship)) {
                    placed = true;
                    break;
                }
            }
            if (!placed) {
                allPlaced = false;
                break;
            }
        }

        if (allPlaced) return;
    }
}

void Game::startBattle() {
    enemyAI.reset();
    enemyAI.generateFleet(enemyBoard, MAX_POINTS);
    for (int i = 0; i < 5; ++i) cards[i].used = false;
    activeCardIndex = -1;
    cardHorizontal = true;
    intelActive = false;
    isPlayerTurn = true;
    botTurnTimer = 0.0f;
    currentState = GameState::BATTLE;
}

void Game::saveGameData(const char* filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    file << wins << " " << losses << "\n";
    for (int i = 0; i < 9; ++i) {
        file << fleetOptions[i].count << " ";
    }
    file << "\n";
    for (int i = 0; i < 5; ++i) {
        file << (cards[i].selected ? 1 : 0) << " ";
    }
    file << "\n";
}

void Game::loadGameData(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    int loadedWins = 0, loadedLosses = 0;
    int loadedFleet[9] = { 0 };
    int loadedCards[5] = { 0 };

    if (!(file >> loadedWins >> loadedLosses)) return;
    for (int i = 0; i < 9; ++i) {
        if (!(file >> loadedFleet[i])) return;
    }
    for (int i = 0; i < 5; ++i) {
        if (!(file >> loadedCards[i])) return;
    }

    wins = loadedWins;
    losses = loadedLosses;
    for (int i = 0; i < 9; ++i) fleetOptions[i].count = loadedFleet[i];
    for (int i = 0; i < 5; ++i) cards[i].selected = (loadedCards[i] != 0);
}

// ============================================================================
// EKRANY GRY
// ============================================================================

void Game::drawMenu() {
    DrawText("WATER CARDS", 480, 160, 48, WHITE);

    int usedPoints = 0;
    for (int i = 0; i < 9; ++i) {
        usedPoints += fleetOptions[i].count * fleetOptions[i].cost;
    }
    bool fleetReady = (usedPoints == MAX_POINTS);

    Color startBg = fleetReady ? LIGHTGRAY : Color{ 160, 160, 160, 140 };
    if (drawButton(btnStart, "START", 24, startBg, fleetReady ? GRAY : startBg, fleetReady ? BLACK : DARKGRAY)) {
        if (fleetReady) {
            playerBoard.clear();
            enemyBoard.clear();
            shipsToPlace.clear();
            currentShipIndex = 0;
            statsSaved = false;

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

    if (drawButton(btnLoadout, "LOADOUT", 24, LIGHTGRAY, GRAY, BLACK)) {
        currentState = GameState::LOADOUT;
    }

    // Statystyki z pliku save.txt
    DrawRectangle(440, 440, 400, 60, { 20, 55, 100, 255 });
    DrawRectangleLines(440, 440, 400, 60, WHITE);
    DrawText(TextFormat("Wygrane: %d   |   Przegrane: %d", wins, losses), 480, 460, 22, WHITE);
}

void Game::drawLoadout() {
    DrawText("FLEET LOADOUT", 490, 45, 36, WHITE);

    if (drawButton(btnBackToMenu, "< MENU", 20, LIGHTGRAY, GRAY, BLACK)) {
        saveGameData("save.txt");
        currentState = GameState::MENU;
    }

    int usedPoints = 0;
    for (int i = 0; i < 9; ++i) {
        usedPoints += fleetOptions[i].count * fleetOptions[i].cost;
    }

    // Siatka 3x3 wyboru jednostek
    for (int i = 0; i < 9; ++i) {
        int col = i % 3;
        int row = i / 3;
        float cardX = 60.0f + col * 260.0f;
        float cardY = 130.0f + row * 170.0f;

        DrawRectangle(static_cast<int>(cardX), static_cast<int>(cardY), 240, 150, WHITE);
        DrawRectangleLines(static_cast<int>(cardX), static_cast<int>(cardY), 240, 150, DARKGRAY);

        DrawText(TextFormat("%s (%d pkt)", fleetOptions[i].name, fleetOptions[i].cost),
                 static_cast<int>(cardX + 10), static_cast<int>(cardY + 12), 16, BLACK);

        DrawRectangle(static_cast<int>(cardX + 15), static_cast<int>(cardY + 45), 75, 75, WHITE);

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

        Rectangle btnMinus = { cardX + 108.0f, cardY + 65.0f, 34.0f, 34.0f };
        Rectangle btnPlus  = { cardX + 188.0f, cardY + 65.0f, 34.0f, 34.0f };

        if (drawButton(btnMinus, "-", 22, LIGHTGRAY, GRAY, BLACK)) {
            if (fleetOptions[i].count > 0) fleetOptions[i].count--;
        }

        DrawText(TextFormat("%d", fleetOptions[i].count),
                 static_cast<int>(cardX + 158), static_cast<int>(cardY + 71), 24, BLACK);

        bool canAfford = (usedPoints + fleetOptions[i].cost <= MAX_POINTS);
        Color plusBg = canAfford ? LIGHTGRAY : Color{ 200, 200, 200, 120 };
        if (drawButton(btnPlus, "+", 22, plusBg, canAfford ? GRAY : plusBg, canAfford ? BLACK : GRAY)) {
            if (canAfford) fleetOptions[i].count++;
        }
    }

    // Prawy panel: budżet floty i wybór kart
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

    if (drawButton({ 920.0f, 290.0f, 240.0f, 40.0f }, "WYCZYSC FLOTE", 18, LIGHTGRAY, GRAY, BLACK)) {
        for (int i = 0; i < 9; ++i) fleetOptions[i].count = 0;
    }

    DrawLine(880, 350, 1200, 350, GRAY);

    int selectedCards = 0;
    for (int i = 0; i < 5; ++i) {
        if (cards[i].selected) selectedCards++;
    }

    DrawText(TextFormat("KARTY TAKTYCZNE (%d / %d)", selectedCards, MAX_CARDS), 905, 365, 20, WHITE);

    int hoveredCard = -1;
    Vector2 mousePos = GetMousePosition();

    for (int i = 0; i < 5; ++i) {
        Rectangle cardRect = { 872.0f + i * 68.0f, 400.0f, 62.0f, 92.0f };
        bool hovered = CheckCollisionPointRec(mousePos, cardRect);
        if (hovered) hoveredCard = i;

        if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (cards[i].selected) {
                cards[i].selected = false;
            } else if (selectedCards < MAX_CARDS) {
                cards[i].selected = true;
            }
        }

        Texture2D tex = cardTextures[i];
        Rectangle src = { 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) };
        Color tint = cards[i].selected ? WHITE : Color{ 150, 150, 150, 210 };
        DrawTexturePro(tex, src, cardRect, { 0.0f, 0.0f }, 0.0f, tint);

        if (cards[i].selected) {
            DrawRectangleLinesEx(cardRect, 3.0f, GOLD);
        } else if (hovered) {
            DrawRectangleLinesEx(cardRect, 2.0f, WHITE);
        }
    }

    DrawRectangle(872, 505, 336, 98, { 15, 40, 75, 255 });
    DrawRectangleLines(872, 505, 336, 98, LIGHTGRAY);

    if (hoveredCard != -1) {
        DrawText(cards[hoveredCard].name, 884, 515, 18, GOLD);
        DrawText(cards[hoveredCard].desc1, 884, 542, 14, WHITE);
        DrawText(cards[hoveredCard].desc2, 884, 565, 14, LIGHTGRAY);
    } else {
        DrawText("Najedz na karte, aby poznac opis.", 884, 532, 15, LIGHTGRAY);
        DrawText("Kliknij, aby wybrac (max 3).", 884, 558, 15, GRAY);
    }
}

void Game::drawPlacement() {
    DrawText("ROZSTAW SWOJA FLOTE", 450, 45, 34, WHITE);

    if (drawButton(btnBackToMenu, "< MENU", 20, LIGHTGRAY, GRAY, BLACK)) {
        currentState = GameState::MENU;
    }

    playerBoard.draw(PLAYER_BOARD_X, BOARDS_Y, CELL_SIZE, false);
    for (const auto& ship : playerBoard.getShips()) {
        ship->draw(PLAYER_BOARD_X, BOARDS_Y, CELL_SIZE, shipTextures[ship->getTextureIndex()]);
    }

    if (currentShipIndex < static_cast<int>(shipsToPlace.size())) {
        auto& currentShip = shipsToPlace[currentShipIndex];

        if (IsKeyPressed(KEY_R) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            currentShip->rotate();
        }

        int mouseX = GetMouseX();
        int mouseY = GetMouseY();
        bool mouseOnBoard = (mouseX >= PLAYER_BOARD_X && mouseX < PLAYER_BOARD_X + Board::SIZE * CELL_SIZE &&
                             mouseY >= BOARDS_Y && mouseY < BOARDS_Y + Board::SIZE * CELL_SIZE);

        if (mouseOnBoard) {
            int gridX = (mouseX - PLAYER_BOARD_X) / CELL_SIZE;
            int gridY = (mouseY - BOARDS_Y) / CELL_SIZE;

            currentShip->setPosition(gridX, gridY);
            bool valid = playerBoard.canPlaceShip(currentShip);

            currentShip->draw(PLAYER_BOARD_X, BOARDS_Y, CELL_SIZE, shipTextures[currentShip->getTextureIndex()]);

            Color highlight = valid ? Fade(GREEN, 0.35f) : Fade(RED, 0.45f);
            for (const auto& coord : currentShip->getOccupiedCoords()) {
                int cx = PLAYER_BOARD_X + coord.first * CELL_SIZE;
                int cy = BOARDS_Y + coord.second * CELL_SIZE;
                DrawRectangle(cx, cy, CELL_SIZE, CELL_SIZE, highlight);
            }

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && valid) {
                playerBoard.placeShip(currentShip);
                currentShipIndex++;

                if (currentShipIndex >= static_cast<int>(shipsToPlace.size())) {
                    startBattle();
                    return;
                }
            }
        }
    }

    // Prawy panel z instrukcją i przyciskami
    DrawRectangle(640, 120, 480, 400, { 20, 55, 100, 255 });
    DrawRectangleLines(640, 120, 480, 400, WHITE);

    DrawText("INSTRUKCJA", 790, 150, 26, WHITE);
    DrawText(TextFormat("Pozostalo statkow: %d / %d",
             static_cast<int>(shipsToPlace.size()) - currentShipIndex,
             static_cast<int>(shipsToPlace.size())),
             680, 210, 22, GOLD);

    DrawText("- Najedz myszka na plansze", 680, 265, 20, LIGHTGRAY);
    DrawText("- LPM: Postaw statek", 680, 298, 20, LIGHTGRAY);
    DrawText("- PPM lub klawisz R: Obroc statek", 680, 331, 20, LIGHTGRAY);

    if (drawButton({ 670.0f, 385.0f, 200.0f, 45.0f }, "LOSUJ FLOTE", 20, GOLD, ORANGE, BLACK)) {
        randomizePlacement();
        currentShipIndex = static_cast<int>(shipsToPlace.size());
    }

    if (drawButton({ 890.0f, 385.0f, 200.0f, 45.0f }, "WYCZYSC PLANSZE", 18, LIGHTGRAY, GRAY, BLACK)) {
        playerBoard.clear();
        currentShipIndex = 0;
    }

    if (currentShipIndex >= static_cast<int>(shipsToPlace.size())) {
        if (drawButton({ 740.0f, 450.0f, 280.0f, 50.0f }, "ROZPOCZNIJ BITWE!", 22, GREEN, LIME, BLACK)) {
            startBattle();
        }
    }
}

void Game::drawBattle() {
    if (drawButton(btnBackToMenu, "< MENU", 20, LIGHTGRAY, GRAY, BLACK)) {
        currentState = GameState::MENU;
        return;
    }

    DrawText("YOU", PLAYER_BOARD_X + 160, 70, 30, WHITE);
    DrawText("ENEMY", ENEMY_BOARD_X + 140, 70, 30, { 255, 110, 110, 255 });

    if (isPlayerTurn) {
        DrawText("=>", 615, 130, 44, GREEN);
        DrawText("TWOJA TURA", 575, 180, 20, GREEN);
    } else {
        DrawText("<=", 615, 130, 44, { 255, 110, 110, 255 });
        DrawText("TURA WROGA", 575, 180, 20, { 255, 110, 110, 255 });
    }

    // Raport karty WYWIAD
    if (intelActive) {
        DrawRectangle(520, 225, 240, 295, { 20, 55, 100, 255 });
        DrawRectangleLines(520, 225, 240, 295, GOLD);
        DrawText("FLOTA WROGA:", 562, 238, 18, GOLD);

        int totalShips[9] = { 0 };
        int aliveShips[9] = { 0 };
        for (const auto& ship : enemyBoard.getShips()) {
            int idx = ship->getTextureIndex();
            totalShips[idx]++;
            if (!ship->isSunk()) aliveShips[idx]++;
        }

        int rowY = 270;
        for (int i = 0; i < 9; ++i) {
            if (totalShips[i] > 0) {
                Color c = (aliveShips[i] > 0) ? WHITE : GRAY;
                DrawText(TextFormat("%s: %d/%d", fleetOptions[i].name, aliveShips[i], totalShips[i]),
                         535, rowY, 16, c);
                rowY += 26;
            }
        }
    }

    // Plansza gracza
    playerBoard.draw(PLAYER_BOARD_X, BOARDS_Y, CELL_SIZE, false);
    for (const auto& ship : playerBoard.getShips()) {
        ship->draw(PLAYER_BOARD_X, BOARDS_Y, CELL_SIZE, shipTextures[ship->getTextureIndex()]);
    }
    playerBoard.drawHitOverlays(PLAYER_BOARD_X, BOARDS_Y, CELL_SIZE);

    // Plansza wroga (widoczne tylko zatopione okręty)
    enemyBoard.draw(ENEMY_BOARD_X, BOARDS_Y, CELL_SIZE, true);
    for (const auto& ship : enemyBoard.getShips()) {
        if (ship->isSunk()) {
            ship->draw(ENEMY_BOARD_X, BOARDS_Y, CELL_SIZE, shipTextures[ship->getTextureIndex()]);
        }
    }
    enemyBoard.drawHitOverlays(ENEMY_BOARD_X, BOARDS_Y, CELL_SIZE);

    // Dolny pasek kart
    int slot = 0;
    int hoveredBattleCard = -1;
    Vector2 mousePos = GetMousePosition();

    for (int i = 0; i < 5; ++i) {
        if (!cards[i].selected) continue;

        bool isActive = (activeCardIndex == i);
        float yOffset = isActive ? -10.0f : 0.0f;
        Rectangle cardRect = { 100.0f + slot * 125.0f, 545.0f + yOffset, 105.0f, 150.0f };
        bool hovered = CheckCollisionPointRec(mousePos, cardRect);
        if (hovered) hoveredBattleCard = i;

        Texture2D tex = cardTextures[i];
        Rectangle src = { 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) };
        Color tint = cards[i].used ? Color{ 100, 100, 100, 140 } : WHITE;
        DrawTexturePro(tex, src, cardRect, { 0.0f, 0.0f }, 0.0f, tint);

        if (cards[i].used) {
            DrawRectangleRec(cardRect, Fade(BLACK, 0.45f));
            DrawText("ZUZYTA", static_cast<int>(cardRect.x + 18), static_cast<int>(cardRect.y + 66), 16, LIGHTGRAY);
        } else if (isActive) {
            DrawRectangleLinesEx(cardRect, 4.0f, GOLD);
        } else if (hovered && isPlayerTurn) {
            DrawRectangleLinesEx(cardRect, 3.0f, WHITE);
        }

        if (isPlayerTurn && !cards[i].used && hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (cards[i].type == CardType::WYWIAD) {
                intelActive = true;
                cards[i].used = true;
                activeCardIndex = -1;
            } else if (cards[i].type == CardType::RAKIETA) {
                enemyBoard.hitRandomShipCell();
                cards[i].used = true;
                activeCardIndex = -1;
                if (enemyBoard.allShipsSunk()) {
                    playerWon = true;
                    currentState = GameState::GAME_OVER;
                }
            } else {
                activeCardIndex = (activeCardIndex == i) ? -1 : i;
            }
        }
        slot++;
    }

    // Ramka opisu karty
    DrawRectangle(500, 555, 680, 130, { 20, 55, 100, 255 });
    DrawRectangleLines(500, 555, 680, 130, WHITE);

    int infoCard = (hoveredBattleCard != -1) ? hoveredBattleCard : activeCardIndex;
    if (infoCard != -1) {
        DrawText(cards[infoCard].name, 520, 570, 24, GOLD);
        DrawText(cards[infoCard].desc1, 520, 606, 18, WHITE);
        DrawText(cards[infoCard].desc2, 520, 634, 18, LIGHTGRAY);
        if (activeCardIndex == infoCard) {
            DrawText("AKTYWNA: kliknij cel na planszy wroga (kliknij karte ponownie = anuluj)", 520, 660, 15, GREEN);
        }
    } else {
        DrawText("KARTY TAKTYCZNE", 520, 575, 22, WHITE);
        DrawText("Najedz na karte po lewej, aby zobaczyc opis jej dzialania.", 520, 610, 18, LIGHTGRAY);
        DrawText("Kliknij w karte podczas swojej tury, aby jej uzyc (1x na bitwe).", 520, 638, 18, LIGHTGRAY);
    }

    // Obsługa celowania i strzałów
    if (isPlayerTurn && currentState == GameState::BATTLE) {
        if (activeCardIndex != -1 && (IsKeyPressed(KEY_R) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))) {
            cardHorizontal = !cardHorizontal;
        }

        int mouseX = GetMouseX();
        int mouseY = GetMouseY();
        bool mouseOnEnemy = (mouseX >= ENEMY_BOARD_X && mouseX < ENEMY_BOARD_X + Board::SIZE * CELL_SIZE &&
                             mouseY >= BOARDS_Y && mouseY < BOARDS_Y + Board::SIZE * CELL_SIZE);

        if (mouseOnEnemy) {
            int gx = (mouseX - ENEMY_BOARD_X) / CELL_SIZE;
            int gy = (mouseY - BOARDS_Y) / CELL_SIZE;

            if (activeCardIndex == -1) {
                if (!enemyBoard.hasBeenShot(gx, gy)) {
                    DrawRectangle(ENEMY_BOARD_X + gx * CELL_SIZE, BOARDS_Y + gy * CELL_SIZE,
                                  CELL_SIZE, CELL_SIZE, Fade(GOLD, 0.4f));

                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        bool hit = enemyBoard.receiveShot(gx, gy);
                        if (enemyBoard.allShipsSunk()) {
                            playerWon = true;
                            currentState = GameState::GAME_OVER;
                        } else if (!hit) {
                            isPlayerTurn = false;
                            botTurnTimer = 0.55f;
                        }
                    }
                }
            } else if (cards[activeCardIndex].type == CardType::SALWA) {
                for (int d = -1; d <= 1; ++d) {
                    int tx = cardHorizontal ? gx + d : gx;
                    int ty = cardHorizontal ? gy : gy + d;
                    if (enemyBoard.isInside(tx, ty)) {
                        DrawRectangle(ENEMY_BOARD_X + tx * CELL_SIZE, BOARDS_Y + ty * CELL_SIZE,
                                      CELL_SIZE, CELL_SIZE, Fade(ORANGE, 0.45f));
                    }
                }

                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    bool anyHit = false;
                    for (int d = -1; d <= 1; ++d) {
                        int tx = cardHorizontal ? gx + d : gx;
                        int ty = cardHorizontal ? gy : gy + d;
                        if (enemyBoard.isInside(tx, ty) && !enemyBoard.hasBeenShot(tx, ty)) {
                            if (enemyBoard.receiveShot(tx, ty)) anyHit = true;
                        }
                    }
                    cards[activeCardIndex].used = true;
                    activeCardIndex = -1;

                    if (enemyBoard.allShipsSunk()) {
                        playerWon = true;
                        currentState = GameState::GAME_OVER;
                    } else if (!anyHit) {
                        isPlayerTurn = false;
                        botTurnTimer = 0.55f;
                    }
                }
            } else if (cards[activeCardIndex].type == CardType::SONAR) {
                for (int dy = -1; dy <= 1; ++dy) {
                    for (int dx = -1; dx <= 1; ++dx) {
                        int tx = gx + dx;
                        int ty = gy + dy;
                        if (enemyBoard.isInside(tx, ty)) {
                            DrawRectangle(ENEMY_BOARD_X + tx * CELL_SIZE, BOARDS_Y + ty * CELL_SIZE,
                                          CELL_SIZE, CELL_SIZE, Fade(GREEN, 0.35f));
                        }
                    }
                }

                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    for (int dy = -1; dy <= 1; ++dy) {
                        for (int dx = -1; dx <= 1; ++dx) {
                            enemyBoard.scanCell(gx + dx, gy + dy);
                        }
                    }
                    cards[activeCardIndex].used = true;
                    activeCardIndex = -1;
                }
            } else if (cards[activeCardIndex].type == CardType::TORPEDA) {
                for (int k = 0; k < Board::SIZE; ++k) {
                    int tx = cardHorizontal ? k : gx;
                    int ty = cardHorizontal ? gy : k;
                    DrawRectangle(ENEMY_BOARD_X + tx * CELL_SIZE, BOARDS_Y + ty * CELL_SIZE,
                                  CELL_SIZE, CELL_SIZE, Fade(SKYBLUE, 0.4f));
                }

                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    bool hit = false;
                    for (int k = 0; k < Board::SIZE; ++k) {
                        int tx = cardHorizontal ? k : gx;
                        int ty = cardHorizontal ? gy : k;
                        if (enemyBoard.getCellState(tx, ty) == cellState::SHIP) {
                            enemyBoard.receiveShot(tx, ty);
                            hit = true;
                            break;
                        } else {
                            enemyBoard.scanCell(tx, ty);
                        }
                    }
                    cards[activeCardIndex].used = true;
                    activeCardIndex = -1;

                    if (enemyBoard.allShipsSunk()) {
                        playerWon = true;
                        currentState = GameState::GAME_OVER;
                    } else if (!hit) {
                        isPlayerTurn = false;
                        botTurnTimer = 0.55f;
                    }
                }
            }
        }
    } else if (currentState == GameState::BATTLE) {
        botTurnTimer -= GetFrameTime();
        if (botTurnTimer <= 0.0f) {
            bool hit = enemyAI.takeTurn(playerBoard);
            if (playerBoard.allShipsSunk()) {
                playerWon = false;
                currentState = GameState::GAME_OVER;
            } else if (hit) {
                botTurnTimer = 0.55f;
            } else {
                isPlayerTurn = true;
            }
        }
    }
}

void Game::drawGameOver() {
    if (!statsSaved) {
        if (playerWon) wins++;
        else losses++;
        saveGameData("save.txt");
        statsSaved = true;
    }

    DrawText(playerWon ? "ZWYCIESTWO!" : "PORAZKA!",
             playerWon ? 500 : 535, 35, 44, playerWon ? GREEN : RED);

    playerBoard.draw(PLAYER_BOARD_X, BOARDS_Y, CELL_SIZE, false);
    for (const auto& ship : playerBoard.getShips()) {
        ship->draw(PLAYER_BOARD_X, BOARDS_Y, CELL_SIZE, shipTextures[ship->getTextureIndex()]);
    }
    playerBoard.drawHitOverlays(PLAYER_BOARD_X, BOARDS_Y, CELL_SIZE);

    enemyBoard.draw(ENEMY_BOARD_X, BOARDS_Y, CELL_SIZE, false);
    for (const auto& ship : enemyBoard.getShips()) {
        ship->draw(ENEMY_BOARD_X, BOARDS_Y, CELL_SIZE, shipTextures[ship->getTextureIndex()]);
    }
    enemyBoard.drawHitOverlays(ENEMY_BOARD_X, BOARDS_Y, CELL_SIZE);

    if (drawButton({ 520.0f, 570.0f, 240.0f, 50.0f }, "POWROT DO MENU", 22, LIGHTGRAY, GRAY, BLACK)) {
        currentState = GameState::MENU;
    }
}