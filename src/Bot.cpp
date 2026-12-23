#include "../include/Bot.hpp"
#include <algorithm>
// Jeśli nie wiesz co tutaj się dzieje to przeczytaj Bot.hpp

// ======================== RANDOM BOT ===============================
RandomBot::RandomBot(std::mt19937& gen)
    : randCol(0, GameConfig::BOARD_SIZE - 1), randRow(0, GameConfig::BOARD_SIZE - 1) {
  possible.reserve(GameConfig::BOARD_SIZE * GameConfig::BOARD_SIZE);
  for (int row = 0; row < GameConfig::BOARD_SIZE; row++) {
    for (int col = 0; col < GameConfig::BOARD_SIZE; col++) {
      possible.push_back({row, col});
    }
  }
  std::shuffle(possible.begin(), possible.end(), gen);
}

GameConfig::Coordinates RandomBot::chooseShot() {
  if (!possible.empty()) {
    GameConfig::Coordinates guess = possible.back();
    possible.pop_back();
    return guess;
  }
  // NIE POWINNO TUTAJ DOSC
  return {0, 0};
}

void RandomBot::recordResult(GameConfig::Coordinates where, GameConfig::ShotResult result) {}

// ========================= BOT =======================================
Bot::Bot() : gen(std::random_device{}()), randomBot(gen) {}
GameConfig::Coordinates Bot::chooseShot() {
  if (Bot::botIdx == 0) { // Random Bot
    return Bot::randomBot.chooseShot();
  } else {
    // NIE POWINNO TU BYC
    return Bot::randomBot.chooseShot();
  }
}
void Bot::recordResult(GameConfig::Coordinates where, GameConfig::ShotResult result) {
  if (Bot::botIdx == 0) { // Random Bot
    Bot::randomBot.recordResult(where, result);
  } else {
    // NIE POWINNO TU BYC
    Bot::randomBot.recordResult(where, result);
  }
}
