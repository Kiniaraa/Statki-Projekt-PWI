#pragma once
#include <vector>

namespace GameConfig {

const int BOARD_SIZE = 10;

//========== ZASADY GRY
const bool ALLOW_ADJACENT_SHIPS = false; // ani bokiem ani rogiem

// Hasbro 2002
const std::vector<int> FLEET = {5, 4, 3, 3, 2}; // https://en.wikipedia.org/wiki/Battleship_(game)

struct Coordinates {
  int row, col;
};

enum class ShotResult { Miss, Hit, Sunk };
} // namespace GameConfig