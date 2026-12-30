#include "Board.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>
void testDimensions()
{
    Board classic;
    assert(classic.getWidth() == GameConfig::BOARD_SIZE);
    assert(classic.getHeight() == GameConfig::BOARD_SIZE);
    Board custom(7, 5);
    assert(custom.getWidth() == 7);
    assert(custom.getHeight() == 5);
}
void testBoundaries()
{
    Board board(7, 5);
    assert(board.isInside({0, 0}));
    assert(board.isInside({4, 6}));
    assert(!board.isInside({5, 6}));
    assert(!board.isInside({4, 7}));
    assert(!board.isInside({-1, 0}));
    assert(!board.isInside({0, -1}));
}
void testInitialState()
{
    Board board(7, 5);
    for (int row = 0; row < board.getHeight(); row++)
    {
        for (int col = 0; col < board.getWidth(); col++)
        {
            const Cell& cell = board.getCell({row, col});
            assert(cell.terrain == TerrainType::Water);
            assert(!cell.isOccupied());
        }
    }
}
void testInvalidDimensions()
{
    bool exceptionThrown = false;
    try
    {
        Board board(0, 5);
    }
    catch (const std::invalid_argument&)
    {
        exceptionThrown = true;
    }
    assert(exceptionThrown);
}
void testInvalidCoordinates()
{
    Board board(7, 5);
    bool exceptionThrown = false;
    try
    {
        board.getCell({10, 10});
    }
    catch (const std::out_of_range&)
    {
        exceptionThrown = true;
    }
    assert(exceptionThrown);
}
int main()
{
    testDimensions();
    testBoundaries();
    testInitialState();
    testInvalidDimensions();
    testInvalidCoordinates();

    std::cout << "All board structure tests passed!\n";

    return 0;
}