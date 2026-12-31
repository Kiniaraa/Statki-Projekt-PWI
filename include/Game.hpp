#pragma once
#include <array>
#include "Player.hpp"
#include "GameConfig.hpp"

/*
UWAGA! Klasa Game jest głównym silnikiem gry – zarządza stanem i etapami rozgrywki!

Game game; // Tworzy instancję silnika gry
game.run(); // Uruchamia główną pętlę maszyny stanów
game.setState(GameState::ShipPlacement); // Zmienia aktualny etap gry
*/

//==============================STANY I TRYBY GRY=================================
// określają aktualny etap rozgrywki oraz wybrany tryb (PvP lub z komputerem)

enum class GameState {
    MainMenu,       // Menu główne (wybór trybu / start gry)
    ShipPlacement,  // Etap rozmieszczania statków na planszach
    PlayerTurn,     // Tura gracza (człowieka)
    BotTurn,        // Tura przeciwnika komputerowego
    GameOver,       // Koniec partii i podsumowanie wyniku
    Exit            // Wyjście z programu (zakończenie pętli głównej)
};

enum class GameMode {
    PlayerVsPlayer, // Rozgrywka dwóch graczy (PvP)
    PlayerVsBot     // Rozgrywka z komputerem (PvE)
};

//==============================SILNIK GRY========================================
// koordynuje przebieg rozgrywki, przełącza etapy oraz przechowuje graczy

class Game {
private:
    GameState currentState;         // Aktualny etap maszyny stanów
    GameMode gameMode;              // Wybrany tryb rozgrywki (PvP / PvE)
    std::array<Player, 2> players;  // Dwóch uczestników rozgrywki wraz z ich planszami
    int currentPlayerIndex;         // Indeks aktywnego gracza (0 lub 1)

    // Prywatne metody obsługujące poszczególne etapy gry
    void handleMainMenu();
    void handleShipPlacement();
    void handlePlayerTurn();
    void handleBotTurn();
    void handleGameOver();

public:
    Game();

    // Główna pętla sterująca przebiegiem gry
    void run();

    // Zarządzanie stanem rozgrywki
    void setState(GameState newState);
    GameState getState() const;
    GameMode getGameMode() const;
};
