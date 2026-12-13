#pragma once

#include <array>
#include <vector>

#include "Config.h"

class Tile {
public:
    Tile(int x, int y);

    void addNeighbour(Direction direction, Tile* tile);
    Tile* getNeighbour(Direction direction) const;
    std::vector<Direction> getDirections() const;
    const std::vector<int>& getPossibilities() const;

    void collapse();
    bool constrain(const std::vector<int>& neighbourPossibilities, Direction direction);

    std::vector<int> possibilities;
    int entropy;

private:
    int m_x;
    int m_y;
    std::array<Tile*, 4> m_neighbours{ nullptr, nullptr, nullptr, nullptr };
};