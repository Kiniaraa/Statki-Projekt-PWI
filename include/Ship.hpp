#pragma once
#include <vector>
#include <cstddef>
#include "Segment.hpp"
class Ship
{
private:
    int id;
    GameConfig::Coordinates position;
    std::vector<Segment> segments;
public:
    Ship(int id,
         GameConfig::Coordinates position,
         std::vector<Segment> segments);
    int getId() const;
    GameConfig::Coordinates getPosition() const;
    const std::vector<Segment>& getSegments() const;
    std::size_t getSize() const;
    bool isSunk() const;
    void damageSegment(std::size_t segmentIndex, int damage);
};