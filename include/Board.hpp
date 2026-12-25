#pragma once
#include <vector>
#include "Cell.hpp"
#include "GameConfig.hpp"
class Board
{
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> grid;
public:
    Board(int width = GameConfig::BOARD_SIZE,
          int height = GameConfig::BOARD_SIZE);
    int getWidth() const;
    int getHeight() const;
    bool isInside(GameConfig::Coordinates position) const;
    const Cell& getCell(GameConfig::Coordinates position) const;
};