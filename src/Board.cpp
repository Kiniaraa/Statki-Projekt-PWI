#include "Board.hpp"
#include <stdexcept>
Board::Board(int width, int height)
    : width(width), height(height)
{
    if (width <= 0 || height <= 0)
    {
        throw std::invalid_argument("Invalid board dimensions");
    }
    grid.resize(height, std::vector<Cell>(width));
}
int Board::getWidth() const
{
    return width;
}
int Board::getHeight() const
{
    return height;
}
bool Board::isInside(GameConfig::Coordinates position) const
{
    return position.row >= 0 &&
           position.row < height &&
           position.col >= 0 &&
           position.col < width;
}
const Cell& Board::getCell(GameConfig::Coordinates position) const
{
    if (!isInside(position))
    {
        throw std::out_of_range("Coordinates outside the board");
    }
    return grid[position.row][position.col];
}