#pragma once
#include <stdexcept>
#include "GameConfig.hpp"
struct Segment
{
    GameConfig::Coordinates offset;
    int maxHP;
    int currentHP;
    Segment(GameConfig::Coordinates offset, int hp = 1)
        : offset(offset), maxHP(hp), currentHP(hp)
    {
        if (hp <= 0)
        {
            throw std::invalid_argument("Invalid segment HP");
        }
    }
    bool isDestroyed() const
    {
        return currentHP == 0;
    }
};