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

    // Draw one frame of the raw noise map in greyscale
    void drawNoiseMap(const std::vector<std::vector<double>>& noiseMap);

    // Block until a key is pressed. If a noise map is provided, SPACE
    // toggles between the tiles and the greyscale noise map. Returns true
    // if the user wants to quit (window close, ESC or Q), false for any
    // other key.
    bool waitForKey(const std::vector<std::vector<int>>& terrainTypeMap,
                    const std::vector<std::vector<double>>& noiseMap = {});

    // True if the user asked to quit (window close, ESC or Q)
    bool shouldQuit() const;

private:
    static int getTileIndexForType(const int tileCorners[4], int terrainType);

    Texture2D m_tileSheet;
};