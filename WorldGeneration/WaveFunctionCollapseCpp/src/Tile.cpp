#include "Tile.h"

#include <algorithm>

// Constructs a Tile at (x, y) with every tile type as a possibility,
// setting entropy to the initial number of possibilities.
Tile::Tile(int x, int y)
    : m_x(x), m_y(y), entropy(0) {
    for (const auto& rule : tileRules()) {
        possibilities.push_back(rule.first);
    }
    entropy = static_cast<int>(possibilities.size());
}

// Registers the tile adjacent to this tile in the given direction.
void Tile::addNeighbour(Direction direction, Tile* tile) {
    m_neighbours[direction] = tile;
}

// Returns the neighbouring tile in the given direction (may be nullptr).
Tile* Tile::getNeighbour(Direction direction) const {
    return m_neighbours[direction];
}

// Returns the list of directions in which this tile has a neighbour.
std::vector<Direction> Tile::getDirections() const {
    std::vector<Direction> directions;
    for (int i = 0; i < 4; ++i) {
        if (m_neighbours[i] != nullptr) {
            directions.push_back(static_cast<Direction>(i));
        }
    }
    return directions;
}

// Returns the list of tile types that are still possible for this tile.
const std::vector<int>& Tile::getPossibilities() const {
    return possibilities;
}

// Collapses the tile to a single possibility chosen at random according
// to the tile weights, then sets entropy to zero.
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

// Constrains this tile against a neighbour's possibilities: removes any
// possibility whose connector on the opposite side is not compatible with
// the neighbour. Returns true if the possibility list was reduced.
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