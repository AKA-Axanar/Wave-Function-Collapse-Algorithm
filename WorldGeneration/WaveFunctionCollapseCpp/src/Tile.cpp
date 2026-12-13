#include "Tile.h"

#include <algorithm>

Tile::Tile(int x, int y)
    : m_x(x), m_y(y), entropy(0) {
    for (const auto& rule : tileRules()) {
        possibilities.push_back(rule.first);
    }
    entropy = static_cast<int>(possibilities.size());
}

void Tile::addNeighbour(Direction direction, Tile* tile) {
    m_neighbours[direction] = tile;
}

Tile* Tile::getNeighbour(Direction direction) const {
    return m_neighbours[direction];
}

std::vector<Direction> Tile::getDirections() const {
    std::vector<Direction> directions;
    for (int i = 0; i < 4; ++i) {
        if (m_neighbours[i] != nullptr) {
            directions.push_back(static_cast<Direction>(i));
        }
    }
    return directions;
}

const std::vector<int>& Tile::getPossibilities() const {
    return possibilities;
}

void Tile::collapse() {
    // Weighted random choice, equivalent to Python's random.choices(..., weights=..., k=1)
    int totalWeight = 0;
    for (int possibility : possibilities) {
        totalWeight += tileWeights().at(possibility);
    }

    std::uniform_int_distribution<int> distribution(1, totalWeight);
    int roll = distribution(rng());

    for (int possibility : possibilities) {
        roll -= tileWeights().at(possibility);
        if (roll <= 0) {
            possibilities.assign(1, possibility);
            break;
        }
    }

    entropy = 0;
}

bool Tile::constrain(const std::vector<int>& neighbourPossibilities, Direction direction) {
    bool reduced = false;

    if (entropy > 0) {
        std::vector<int> connectors;
        for (int neighbourPossibility : neighbourPossibilities) {
            connectors.push_back(tileRules().at(neighbourPossibility).at(direction));
        }

        // Check opposite side
        Direction opposite;
        if (direction == NORTH)      opposite = SOUTH;
        else if (direction == EAST)  opposite = WEST;
        else if (direction == SOUTH) opposite = NORTH;
        else                         opposite = EAST;

        std::vector<int> remaining;
        for (int possibility : possibilities) {
            if (std::find(connectors.begin(), connectors.end(),
                          tileRules().at(possibility).at(opposite)) == connectors.end()) {
                reduced = true;
            } else {
                remaining.push_back(possibility);
            }
        }

        possibilities = remaining;
        entropy = static_cast<int>(possibilities.size());
    }

    return reduced;
}