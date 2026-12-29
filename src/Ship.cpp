#include "Ship.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>
Ship::Ship(int id,
           GameConfig::Coordinates position,
           std::vector<Segment> segments)
    : id(id), position(position), segments(std::move(segments))
{
    if (this->segments.empty())
    {
        throw std::invalid_argument("Ship cannot be empty");
    }
    for (const Segment& segment : this->segments)
    {
        if (segment.maxHP <= 0 ||
            segment.currentHP < 0 ||
            segment.currentHP > segment.maxHP)
        {
            throw std::invalid_argument("Invalid segment HP");
        }
    }
}
int Ship::getId() const
{
    return id;
}
GameConfig::Coordinates Ship::getPosition() const
{
    return position;
}
const std::vector<Segment>& Ship::getSegments() const
{
    return segments;
}
std::size_t Ship::getSize() const
{
    return segments.size();
}
bool Ship::isSunk() const
{
    for (const Segment& segment : segments)
    {
        if (!segment.isDestroyed())
        {
            return false;
        }
    }
    return true;
}
void Ship::damageSegment(std::size_t segmentIndex, int damage)
{
    if (damage < 0)
    {
        throw std::invalid_argument("Damage cannot be negative");
    }
    Segment& segment = segments.at(segmentIndex);
    segment.currentHP = std::max(0, segment.currentHP - damage);
}