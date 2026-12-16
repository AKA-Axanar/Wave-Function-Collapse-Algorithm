#pragma once

#include <vector>

#include "Config.h"
#include "Tile.h"

class World {
public:
    World(int sizeX, int sizeY);

    int getEntropy(int x, int y);
    int getType(int x, int y);
    int getLowestEntropy();
    std::vector<Tile*> getTilesLowestEntropy();

    // Returns true when every tile in the world has been collapsed.
    bool isCollapsed();

    // Returns 0 when the world is fully collapsed, 1 after one collapse step
    int waveFunctionCollapse();

private:
    int cols;
    int rows;
    std::vector<std::vector<Tile>> tileRows;
};