#pragma once

#include <vector>

#include "raylib.h"

// C++ conversion of the Python project's world_drawer.py, rendered
// with raylib instead of pygame.
class WorldDrawer {
public:
    WorldDrawer();
    ~WorldDrawer();

    // Draw one frame of the terrain type map
    void draw(const std::vector<std::vector<int>>& terrainTypeMap);

    // Block until a key is pressed. Returns true if the user wants to
    // quit (window close, ESC or Q), false for any other key.
    bool waitForKey(const std::vector<std::vector<int>>& terrainTypeMap);

    // True if the user asked to quit (window close, ESC or Q)
    bool shouldQuit() const;

private:
    static int getTileIndexForType(const int tileCorners[4], int terrainType);

    Texture2D m_tileSheet;
};