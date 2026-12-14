#pragma once

#include <array>

// C++ conversion of the Python PerlinNoise project's config.py.

// Spritesheet path, relative to the WorldGeneration folder that contains
// the Assets directory. The actual path is resolved at runtime by
// WorldDrawer (see resolveTileSheetPath) so the program works no matter
// which directory it is launched from.
static const char* TILESHEET_PATH =
    "Assets/SpriteSheets/PunyWorld/punyworld-overworld-tileset-perlin.png";

static const int WINDOW_WIDTH = 1920;
static const int WINDOW_HEIGHT = 1080;
static const int TILESIZE = 16;  // tile width/height in pixels in tilesheet
static const int WORLD_X = (WINDOW_WIDTH + TILESIZE - 1) / TILESIZE;
static const int WORLD_Y = (WINDOW_HEIGHT + TILESIZE - 1) / TILESIZE;

// Terrain types
enum TerrainType {
    OCEAN3 = 0,
    OCEAN2 = 1,
    OCEAN1 = 2,
    BEACH = 3,
    GRASS = 4,
    MOUNTAIN = 5,
    SNOW = 6
};

static const int NUM_TERRAIN_TYPES = 7;

// List of all terrain types, ordered from lower height to higher height
static const std::array<int, NUM_TERRAIN_TYPES> ALL_TERRAIN_TYPES = {
    OCEAN3, OCEAN2, OCEAN1, BEACH, GRASS, MOUNTAIN, SNOW
};

// All tiles in the tilesheet, for each terrain type in ALL_TERRAIN_TYPES.
// Each terrain type has 16 tiles selected by the 4 corner types
// (bit 0 = bottom-right, bit 1 = bottom-left, bit 2 = top-right,
//  bit 3 = top-left).
static const std::array<std::array<std::pair<int, int>, 16>, NUM_TERRAIN_TYPES> TERRAIN_TILES = {{
    // Ocean depth level 3 tiles
    {{
        { 0, 0 }, { 352, 160 }, { 384, 160 }, { 368, 160 },
        { 352, 192 }, { 352, 176 }, { 400, 144 }, { 400, 160 },
        { 384, 192 }, { 416, 144 }, { 384, 176 }, { 416, 208 },
        { 368, 192 }, { 368, 176 }, { 416, 224 }, { 368, 176 }
    }},
    // Ocean depth level 2 tiles
    {{
        { 0, 0 }, { 272, 160 }, { 304, 160 }, { 288, 160 },
        { 272, 192 }, { 272, 176 }, { 336, 144 }, { 320, 160 },
        { 304, 192 }, { 352, 144 }, { 304, 176 }, { 336, 160 },
        { 288, 192 }, { 320, 176 }, { 336, 176 }, { 288, 176 }
    }},
    // Ocean depth level 1 tiles
    {{
        { 0, 0 }, { 192, 160 }, { 224, 160 }, { 208, 160 },
        { 192, 192 }, { 192, 176 }, { 288, 144 }, { 240, 160 },
        { 224, 192 }, { 304, 144 }, { 224, 176 }, { 256, 160 },
        { 208, 192 }, { 240, 176 }, { 256, 176 }, { 208, 176 }
    }},
    // Beach level tiles
    {{
        { 0, 0 }, { 352, 0 }, { 192, 0 }, { 176, 0 },
        { 160, 32 }, { 160, 16 }, { 400, 32 }, { 208, 0 },
        { 192, 32 }, { 416, 32 }, { 192, 16 }, { 224, 0 },
        { 176, 32 }, { 208, 16 }, { 224, 16 }, { 176, 16 }
    }},
    // Grass level tiles
    {{
        { 0, 0 }, { 64, 80 }, { 48, 80 }, { 16, 96 },
        { 64, 64 }, { 32, 80 }, { 48, 96 }, { 32, 96 },
        { 48, 64 }, { 64, 96 }, { 0, 80 }, { 0, 96 },
        { 16, 64 }, { 32, 64 }, { 0, 64 }, { 32, 32 }
    }},
    // Mountain level tiles
    {{
        { 0, 0 }, { 368, 112 }, { 352, 112 }, { 320, 128 },
        { 368, 96 }, { 336, 112 }, { 352, 128 }, { 336, 128 },
        { 352, 96 }, { 368, 128 }, { 304, 112 }, { 304, 128 },
        { 320, 96 }, { 336, 96 }, { 304, 96 }, { 320, 112 }
    }},
    // Snow level tiles
    {{
        { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
        { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
        { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
        { 0, 0 }, { 0, 0 }, { 0, 0 }, { 400, 112 }
    }}
}};

// The order of weight values for each terrain type:
// {OCEAN3, OCEAN2, OCEAN1, BEACH, GRASS, MOUNTAIN, SNOW}
static const std::array<int, NUM_TERRAIN_TYPES> WEIGHTS1 = { 70, 20, 20, 12, 35, 30, 0 };  // Islands
static const std::array<int, NUM_TERRAIN_TYPES> WEIGHTS2 = { 35, 20, 20, 15, 30, 30, 25 };
static const std::array<int, NUM_TERRAIN_TYPES> WEIGHTS3 = { 20, 15, 15, 15, 50, 35, 45 };  // Lakes