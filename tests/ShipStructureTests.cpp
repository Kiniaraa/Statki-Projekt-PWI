#include "Ship.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>
void testCreation()
{
    Ship ship(7, {2, 3}, {
        Segment({0, 0}),
        Segment({1, 0}, 3),
        Segment({1, 1})
    });
    assert(ship.getId() == 7);
    assert(ship.getSize() == 3);
    assert(ship.getPosition().row == 2);
    assert(ship.getPosition().col == 3);
    assert(ship.getSegments()[1].maxHP == 3);
    assert(ship.getSegments()[1].currentHP == 3);
    assert(!ship.isSunk());
}
void testDamage()
{
    Ship ship(1, {0, 0}, {
        Segment({0, 0}, 3)
    });
    ship.damageSegment(0, 1);
    assert(ship.getSegments()[0].currentHP == 2);
    assert(!ship.isSunk());
    ship.damageSegment(0, 10);
    assert(ship.getSegments()[0].currentHP == 0);
    assert(ship.isSunk());
}
void testSinking()
{
    Ship ship(1, {0, 0}, {
        Segment({0, 0}),
        Segment({0, 1})
    });
    ship.damageSegment(0, 1);
    assert(!ship.isSunk());
    ship.damageSegment(1, 1);
    assert(ship.isSunk());
    assert(ship.getSize() == 2);
}
void testEmptyShip()
{
    bool exceptionThrown = false;
    try
    {
        Ship ship(1, {0, 0}, {});
    }
    catch (const std::invalid_argument&)
    {
        exceptionThrown = true;
    }
    assert(exceptionThrown);
}
void testInvalidDamage()
{
    Ship ship(1, {0, 0}, {
        Segment({0, 0})
    });
    bool exceptionThrown = false;
    try
    {
        ship.damageSegment(0, -5);
    }
    catch (const std::invalid_argument&)
    {
        exceptionThrown = true;
    }
    assert(exceptionThrown);
    assert(ship.getSegments()[0].currentHP == 1);
    exceptionThrown = false;
    try
    {
        ship.damageSegment(10, 1);
    }
    catch (const std::out_of_range&)
    {
        exceptionThrown = true;
    }
    assert(exceptionThrown);
}
int main()
{
    testCreation();
    testDamage();
    testSinking();
    testEmptyShip();
    testInvalidDamage();
    std::cout << "All ship structure tests passed!\n";
    return 0;
}