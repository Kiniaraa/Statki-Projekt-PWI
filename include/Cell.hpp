#pragma once
#include <optional>
#include <cstddef>
enum class TerrainType
{
    Water,
    Land,
    ShallowWater,
    DeepWater
};
struct Occupation
{
    int shipId;
    std::size_t segmentIndex;
};
struct Cell
{
    TerrainType terrain = TerrainType::Water;
    std::optional<Occupation> occupant = std::nullopt;
    bool isOccupied() const
    {
        return occupant.has_value();
    }
};