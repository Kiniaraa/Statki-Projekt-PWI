#include <iostream>
#include "Game.hpp"

//==============================IMPLEMENTACJA GAME================================
// definicje pętli głównej, maszyny stanów oraz szkieletu etapów gry

Game::Game() //uruchamia się z bezpiecznymi wartościami
    : currentState(GameState::MainMenu), //ustawia menu główne jako początek
      gameMode(GameMode::PlayerVsBot), //ustawia domyślny tryb gry, tutaj z botem
      players{Player("Gracz 1", false), Player("Komputer", true)}, //tworzy dwóch graczy w tym jeden komputer
      currentPlayerIndex(0) {} //ture rozpocznie gracz spod indeksu 0

void Game::run() {
    while (currentState != GameState::Exit) { //działa aż nie będzie exit
        switch (currentState) { //wchodzi do odpowiedniego etapu
            case GameState::MainMenu:
                handleMainMenu();
                break;

            case GameState::ShipPlacement:
                handleShipPlacement();
                break;

            case GameState::PlayerTurn:
                handlePlayerTurn();
                break;

            case GameState::BotTurn:
                handleBotTurn();
                break;

            case GameState::GameOver:
                handleGameOver();
                break;

            case GameState::Exit:
                break;
        }
    }
}

void Game::setState(GameState newState) { //zmienia aktualny etap
    currentState = newState;
}

GameState Game::getState() const { //zwraca na jakim etapie jest rozgrywka
    return currentState;
}

GameMode Game::getGameMode() const { //zwraca tryb rozgrywki (PvP lub PvB)
    return gameMode;
}

//==============================ETAPY ROZGRYWKI===================================
// metody obsługujące poszczególne stany gry (rozbudowywane w kolejnych zadaniach)

void Game::handleMainMenu() {
    std::cout << "[Game] Etap: MainMenu (wybor trybu rozgrywki)\n";
    // TODO (#2): inicjalizacja nowej rozgrywki i przejście do ShipPlacement
    setState(GameState::ShipPlacement);
}

void Game::handleShipPlacement() {
    std::cout << "[Game] Etap: ShipPlacement (rozmieszczanie statkow)\n";
    // TODO: wywołanie logiki ustawiania statków na planszach graczy
    setState(GameState::PlayerTurn);
}

void Game::handlePlayerTurn() {
    std::cout << "[Game] Etap: PlayerTurn (tura gracza: "
              << players[currentPlayerIndex].getName() << ")\n";
    // TODO (#4, #5): obsługa strzału gracza i przełączenie tury
    if (gameMode == GameMode::PlayerVsBot) {
        setState(GameState::BotTurn);
    } else {
        setState(GameState::GameOver);
    }
}

void Game::handleBotTurn() {
    std::cout << "[Game] Etap: BotTurn (tura komputera: "
              << players[1].getName() << ")\n";
    // TODO (#6): pobranie strzału z players[1].getBotShot() i przekazanie wyniku
    setState(GameState::GameOver);
}

void Game::handleGameOver() {
    std::cout << "[Game] Etap: GameOver (koniec rozgrywki)\n";
    // TODO (#8, #9): podsumowanie wyniku i opcja kolejnej partii
    setState(GameState::Exit);
}
