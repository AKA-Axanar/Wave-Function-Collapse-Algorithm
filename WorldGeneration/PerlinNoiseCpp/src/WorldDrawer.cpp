#include "WorldDrawer.h"

#include <algorithm>
#include <filesystem>
#include <string>

#include "Config.h"

// Resolves the tilesheet path regardless of the current working directory
// by walking up the parent directories until one contains the Assets folder.
// This works both when launched from the project folder (VS F5) and when the
// exe is run directly from vs-build/Win32/<Config>.
static std::string resolveTileSheetPath() {
    std::filesystem::path dir = std::filesystem::current_path();
    for (int i = 0; i < 8 && !dir.empty(); ++i, dir = dir.parent_path()) {
        std::filesystem::path candidate = dir / TILESHEET_PATH;
        if (FileExists(candidate.string().c_str())) {
            return candidate.string();
        }
    }
    return TILESHEET_PATH;  // last resort; raylib will report the failure
}

// Initializes the raylib window and loads the terrain tilesheet texture.
WorldDrawer::WorldDrawer() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Perlin Noise");
    SetTargetFPS(60);
    m_tileSheet = LoadTexture(resolveTileSheetPath().c_str());
}

// Releases the tilesheet texture.
WorldDrawer::~WorldDrawer() {
    UnloadTexture(m_tileSheet);
}

// Computes the tilesheet index for a tile by treating the four corner
// terrain-type matches as bits of a 4-bit bitmask.
int WorldDrawer::getTileIndexForType(const int tileCorners[4], int terrainType) {
    int tileIndex = 0;
    for (int power = 0; power < 4; ++power) {
        if (tileCorners[power] == terrainType) {
            tileIndex += 1 << power;
        }
    }
    return tileIndex;
}

// Draws the terrain-type map, selecting the appropriate tilesheet tile for
// each cell based on its corner terrain types.
void WorldDrawer::draw(const std::vector<std::vector<int>>& terrainTypeMap) {
    BeginDrawing();
    ClearBackground(BLACK);

    for (int y = 0; y < WORLD_Y; ++y) {
        for (int x = 0; x < WORLD_X; ++x) {
            // Get the terrain types of each tile corner:
            // [bottom-right, bottom-left, top-right, top-left]
            int tileCorners[4] = {
                terrainTypeMap[y + 1][x + 1],
                terrainTypeMap[y + 1][x],
                terrainTypeMap[y][x + 1],
                terrainTypeMap[y][x]
            };

            // Use the first terrain type (lowest to highest) present in the corners
            int terrainType = -1;
            for (int type : ALL_TERRAIN_TYPES) {
                if (std::find(std::begin(tileCorners), std::end(tileCorners),
                              type) != std::end(tileCorners)) {
                    terrainType = type;
                    break;
                }
            }
            if (terrainType < 0) {
                continue;
            }

            int tileIndex = getTileIndexForType(tileCorners, terrainType);
            std::pair<int, int> pos = TERRAIN_TILES[terrainType][tileIndex];

            Rectangle source = {
                static_cast<float>(pos.first),
                static_cast<float>(pos.second),
                static_cast<float>(TILESIZE),
                static_cast<float>(TILESIZE)
            };
            Rectangle dest = {
                static_cast<float>(x * TILESIZE),
                static_cast<float>(y * TILESIZE),
                static_cast<float>(TILESIZE),
                static_cast<float>(TILESIZE)
            };
            Vector2 origin = { 0.0f, 0.0f };
            DrawTexturePro(m_tileSheet, source, dest, origin, 0.0f, WHITE);
        }
    }

    EndDrawing();
}

// Draws the raw noise map as a greyscale image, mapping the noise range
// linearly onto black-to-white.
void WorldDrawer::drawNoiseMap(const std::vector<std::vector<double>>& noiseMap) {
    if (noiseMap.empty() || noiseMap[0].empty()) {
        return;
    }

    double minValue = noiseMap[0][0];
    double maxValue = noiseMap[0][0];
    for (const auto& row : noiseMap) {
        for (double value : row) {
            minValue = std::min(minValue, value);
            maxValue = std::max(maxValue, value);
        }
    }
    double totalRange = maxValue - minValue;

    BeginDrawing();
    ClearBackground(BLACK);
    for (size_t y = 0; y < noiseMap.size(); ++y) {
        for (size_t x = 0; x < noiseMap[y].size(); ++x) {
            unsigned char grey = totalRange > 0.0
                ? static_cast<unsigned char>(
                    255.0 * (noiseMap[y][x] - minValue) / totalRange)
                : 0;
            DrawRectangle(
                static_cast<int>(x) * TILESIZE,
                static_cast<int>(y) * TILESIZE,
                TILESIZE, TILESIZE,
                Color{ grey, grey, grey, 255 });
        }
    }
    EndDrawing();
}

// Returns true when the window is closing or the user pressed Escape or Q.
bool WorldDrawer::shouldQuit() const {
    if (WindowShouldClose()) {
        return true;
    }
    int key = GetKeyPressed();
    return key == KEY_ESCAPE || key == KEY_Q;
}

// Displays the terrain map (SPACE toggles to the greyscale noise map) and
// waits for a key. Returns true if the user requested to quit.
bool WorldDrawer::waitForKey(const std::vector<std::vector<int>>& terrainTypeMap,
                             const std::vector<std::vector<double>>& noiseMap) {
    bool showTiles = true;
    while (true) {
        if (WindowShouldClose()) {
            return true;
        }
        if (showTiles) {
            draw(terrainTypeMap);
        } else {
            drawNoiseMap(noiseMap);
        }
        int key = GetKeyPressed();
        if (key == KEY_SPACE && !noiseMap.empty()) {
            showTiles = !showTiles;
        } else if (key != 0) {
            return key == KEY_ESCAPE || key == KEY_Q;
        }
        WaitTime(1.0f / 60.0f);
    }
}