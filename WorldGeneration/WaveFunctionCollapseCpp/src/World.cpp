#include "World.h"

#include "Stack.h"

World::World(int sizeX, int sizeY)
    : cols(sizeX), rows(sizeY) {
    for (int y = 0; y < sizeY; ++y) {
        std::vector<Tile> tiles;
        for (int x = 0; x < sizeX; ++x) {
            tiles.emplace_back(x, y);
        }
        tileRows.push_back(std::move(tiles));
    }

    for (int y = 0; y < sizeY; ++y) {
        for (int x = 0; x < sizeX; ++x) {
            Tile* tile = &tileRows[y][x];
            if (y > 0) {
                tile->addNeighbour(NORTH, &tileRows[y - 1][x]);
            }
            if (x < sizeX - 1) {
                tile->addNeighbour(EAST, &tileRows[y][x + 1]);
            }
            if (y < sizeY - 1) {
                tile->addNeighbour(SOUTH, &tileRows[y + 1][x]);
            }
            if (x > 0) {
                tile->addNeighbour(WEST, &tileRows[y][x - 1]);
            }
        }
    }
}

int World::getEntropy(int x, int y) {
    return tileRows[y][x].entropy;
}

int World::getType(int x, int y) {
    const std::vector<int>& possibilities = tileRows[y][x].getPossibilities();
    if (possibilities.empty()) {
        return TILE_GRASS;
    }
    return possibilities[0];
}

int World::getLowestEntropy() {
    int lowestEntropy = static_cast<int>(tileRules().size());
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x) {
            int tileEntropy = tileRows[y][x].entropy;
            if (tileEntropy > 0) {
                if (tileEntropy < lowestEntropy) {
                    lowestEntropy = tileEntropy;
                }
            }
        }
    }
    return lowestEntropy;
}

std::vector<Tile*> World::getTilesLowestEntropy() {
    int lowestEntropy = static_cast<int>(tileRules().size());
    std::vector<Tile*> tileList;

    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x) {
            int tileEntropy = tileRows[y][x].entropy;
            if (tileEntropy > 0) {
                if (tileEntropy < lowestEntropy) {
                    tileList.clear();
                    lowestEntropy = tileEntropy;
                }
                if (tileEntropy == lowestEntropy) {
                    tileList.push_back(&tileRows[y][x]);
                }
            }
        }
    }
    return tileList;
}

int World::waveFunctionCollapse() {
    std::vector<Tile*> tilesLowestEntropy = getTilesLowestEntropy();

    if (tilesLowestEntropy.empty()) {
        return 0;
    }

    std::uniform_int_distribution<size_t> distribution(0, tilesLowestEntropy.size() - 1);
    Tile* tileToCollapse = tilesLowestEntropy[distribution(rng())];
    tileToCollapse->collapse();

    Stack<Tile*> stack;
    stack.push(tileToCollapse);

    while (!stack.is_empty()) {
        Tile* tile = stack.pop();
        const std::vector<int>& tilePossibilities = tile->getPossibilities();
        std::vector<Direction> directions = tile->getDirections();

        for (Direction direction : directions) {
            Tile* neighbour = tile->getNeighbour(direction);
            if (neighbour->entropy != 0) {
                if (neighbour->constrain(tilePossibilities, direction)) {
                    // When possibilities were reduced, propagate further
                    stack.push(neighbour);
                }
            }
        }
    }

    return 1;
}