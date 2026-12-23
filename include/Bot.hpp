#pragma once
#include <random>
#include <vector>
#include "GameConfig.hpp"

/*
UWAGA! Korzystaj TYLKO z klasy Bot do komunikacji z pozostałymi modułami!

Bot bot(); // Tworzy Bota
auto shot = bot.chooseShot(); // zwraca strzał jako GameConfig::Coordinates
bot.recordResult(where, result); // feedback od gry do bota... where => [Miss/Hit/Sunk]
*/

//==============================STRATEGIE=========================================
// poniżej sa rozne strategie ktore sa wykorzystywane przez klase Bot... lepiej nie uzywac ich samych

// Random Bot:
/*
trzyma losowa liste wszystkich mozliwych strzalow i losowo wybiera jeden jeszcze nie strzelany
*/
class RandomBot {
private:
  std::uniform_int_distribution<int> randCol, randRow;
  std::vector<GameConfig::Coordinates> possible; // pozostale mozliwe strzaly

public:
  RandomBot(std::mt19937& gen);
  GameConfig::Coordinates chooseShot();
  void recordResult(GameConfig::Coordinates where, GameConfig::ShotResult result); // nie obchodzi go to
};

//==================================================================================

// GŁOWNA KLASA
// przekazuje wszystkie wywołania do odpowiednich strategii w zaleznosci od poziomu
class Bot {
private:
  std::mt19937 gen;
  int botIdx = 0; // [0 - Random, 1,2,3...TODO]
  RandomBot randomBot;

public:
  Bot();

  GameConfig::Coordinates chooseShot();
  void recordResult(GameConfig::Coordinates where, GameConfig::ShotResult result);
};
