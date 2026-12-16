#pragma once

#include <array>
#include <map>
#include <random>
#include <string>

// Spritesheet path, relative to the WorldGeneration folder that contains
// the Assets directory. The actual path is resolved at runtime by
// DrawWorld (see resolveSpritesheetPath) so the program works no matter
// which directory it is launched from.
static const char* SPRITESHEET_PATH = "Assets/SpriteSheets/PunyWorld/punyworld-overworld-tileset.png";

// Font path, relative to the WorldGeneration folder that contains the
// Assets directory. Resolved at runtime the same way as the spritesheet.
static const char* FONT_PATH = "Assets/Fonts/CourierPrime-Regular.ttf";

// World size in tiles
static const int WORLD_X = 60;
static const int WORLD_Y = 34;

// Spritesheet tile size (original), and upscale factor
static const int TILESIZE = 16;
static const int SCALETILE = 2;

// Directions
enum Direction {
    NORTH = 0,
    EAST = 1,
    SOUTH = 2,
    WEST = 3
};

// Tile types
enum TileType {
    TILE_GRASS = 0,
    TILE_WATER = 1,
    TILE_FOREST = 2,
    TILE_COASTN = 3,
    TILE_COASTE = 4,
    TILE_COASTS = 5,
    TILE_COASTW = 6,
    TILE_COASTNE = 7,
    TILE_COASTSE = 8,
    TILE_COASTSW = 9,
    TILE_COASTNW = 10,
    TILE_COASTNE2 = 11,
    TILE_COASTSE2 = 12,
    TILE_COASTSW2 = 13,
    TILE_COASTNW2 = 14,
    TILE_ROCKN = 15,
    TILE_ROCKE = 16,
    TILE_ROCKS = 17,
    TILE_ROCKW = 18,
    TILE_ROCKNE = 19,
    TILE_ROCKSE = 20,
    TILE_ROCKSW = 21,
    TILE_ROCKNW = 22,
    TILE_FORESTN = 23,
    TILE_FORESTE = 24,
    TILE_FORESTS = 25,
    TILE_FORESTW = 26,
    TILE_FORESTNE = 27,
    TILE_FORESTSE = 28,
    TILE_FORESTSW = 29,
    TILE_FORESTNW = 30,
    TILE_FORESTNE2 = 31,
    TILE_FORESTSE2 = 32,
    TILE_FORESTSW2 = 33,
    TILE_FORESTNW2 = 34
};

// Returns the name of a TileType as a string (e.g. "TILE_COASTNE").
// Falls back to "TILE_UNKNOWN(<value>)" for out-of-range values.
inline std::string tileTypeName(TileType type) {
    static const std::array<const char*, 35> names = {
        "TILE_GRASS",
        "TILE_WATER",
        "TILE_FOREST",
        "TILE_COASTN",
        "TILE_COASTE",
        "TILE_COASTS",
        "TILE_COASTW",
        "TILE_COASTNE",
        "TILE_COASTSE",
        "TILE_COASTSW",
        "TILE_COASTNW",
        "TILE_COASTNE2",
        "TILE_COASTSE2",
        "TILE_COASTSW2",
        "TILE_COASTNW2",
        "TILE_ROCKN",
        "TILE_ROCKE",
        "TILE_ROCKS",
        "TILE_ROCKW",
        "TILE_ROCKNE",
        "TILE_ROCKSE",
        "TILE_ROCKSW",
        "TILE_ROCKNW",
        "TILE_FORESTN",
        "TILE_FORESTE",
        "TILE_FORESTS",
        "TILE_FORESTW",
        "TILE_FORESTNE",
        "TILE_FORESTSE",
        "TILE_FORESTSW",
        "TILE_FORESTNW",
        "TILE_FORESTNE2",
        "TILE_FORESTSE2",
        "TILE_FORESTSW2",
        "TILE_FORESTNW2"
    };
    int value = static_cast<int>(type);
    if (value < 0 || value >= static_cast<int>(names.size())) {
        return "TILE_UNKNOWN(" + std::to_string(value) + ")";
    }
    return names[value];
}

// Tile edges
enum TileEdge {
    GRASS = 0,
    WATER = 1,
    FOREST = 2,
    COAST_N = 3,
    COAST_E = 4,
    COAST_S = 5,
    COAST_W = 6,
    FOREST_N = 7,
    FOREST_E = 8,
    FOREST_S = 9,
    FOREST_W = 10,
    ROCK_N = 11,
    ROCK_E = 12,
    ROCK_S = 13,
    ROCK_W = 14,
    ROCK = 15
};

// Dictionary of all tile types and tile edges, on the directions [North, East, South, West]
inline const std::map<int, std::array<int, 4>>& tileRules() {
    static const std::map<int, std::array<int, 4>> rules = {
        { TILE_GRASS,    { GRASS, GRASS, GRASS, GRASS } },
        { TILE_WATER,    { WATER, WATER, WATER, WATER } },
        { TILE_FOREST,   { FOREST, FOREST, FOREST, FOREST } },
        { TILE_COASTN,   { GRASS, COAST_N, WATER, COAST_N } },
        { TILE_COASTE,   { COAST_E, GRASS, COAST_E, WATER } },
        { TILE_COASTS,   { WATER, COAST_S, GRASS, COAST_S } },
        { TILE_COASTW,   { COAST_W, WATER, COAST_W, GRASS } },
        { TILE_COASTNE,  { GRASS, GRASS, COAST_E, COAST_N } },
        { TILE_COASTSE,  { COAST_E, GRASS, GRASS, COAST_S } },
        { TILE_COASTSW,  { COAST_W, COAST_S, GRASS, GRASS } },
        { TILE_COASTNW,  { GRASS, COAST_N, COAST_W, GRASS } },
        { TILE_COASTNE2, { COAST_E, COAST_N, WATER, WATER } },
        { TILE_COASTSE2, { WATER, COAST_S, COAST_E, WATER } },
        { TILE_COASTSW2, { WATER, WATER, COAST_W, COAST_S } },
        { TILE_COASTNW2, { COAST_W, WATER, WATER, COAST_N } },
        { TILE_ROCKN,    { ROCK, ROCK_N, GRASS, ROCK_N } },
        { TILE_ROCKE,    { ROCK_E, ROCK, ROCK_E, GRASS } },
        { TILE_ROCKS,    { GRASS, ROCK_S, ROCK, ROCK_S } },
        { TILE_ROCKW,    { ROCK_W, GRASS, ROCK_W, ROCK } },
        { TILE_ROCKNE,   { ROCK_E, ROCK_N, GRASS, GRASS } },
        { TILE_ROCKSE,   { GRASS, ROCK_S, ROCK_E, GRASS } },
        { TILE_ROCKSW,   { GRASS, GRASS, ROCK_W, ROCK_S } },
        { TILE_ROCKNW,   { ROCK_W, GRASS, GRASS, ROCK_N } },
        { TILE_FORESTN,  { FOREST, FOREST_N, GRASS, FOREST_N } },
        { TILE_FORESTE,  { FOREST_E, FOREST, FOREST_E, GRASS } },
        { TILE_FORESTS,  { GRASS, FOREST_S, FOREST, FOREST_S } },
        { TILE_FORESTW,  { FOREST_W, GRASS, FOREST_W, FOREST } },
        { TILE_FORESTNE, { FOREST_E, FOREST_N, GRASS, GRASS } },
        { TILE_FORESTSE, { GRASS, FOREST_S, FOREST_E, GRASS } },
        { TILE_FORESTSW, { GRASS, GRASS, FOREST_W, FOREST_S } },
        { TILE_FORESTNW, { FOREST_W, GRASS, GRASS, FOREST_N } },
        { TILE_FORESTNE2,{ FOREST, FOREST, FOREST_E, FOREST_N } },
        { TILE_FORESTSE2,{ FOREST_E, FOREST, FOREST, FOREST_S } },
        { TILE_FORESTSW2,{ FOREST_W, FOREST_S, FOREST, FOREST } },
        { TILE_FORESTNW2,{ FOREST, FOREST_N, FOREST_W, FOREST } },
    };
    return rules;
}

inline const std::map<int, int>& tileWeights() {
    static const std::map<int, int> weights = {
        { TILE_GRASS,     16 },
        { TILE_WATER,     4 },
        { TILE_FOREST,    5 },
        { TILE_COASTN,    5 },
        { TILE_COASTE,    5 },
        { TILE_COASTS,    5 },
        { TILE_COASTW,    5 },
        { TILE_COASTNE,   5 },
        { TILE_COASTSE,   5 },
        { TILE_COASTSW,   5 },
        { TILE_COASTNW,   5 },
        { TILE_COASTNE2,  2 },
        { TILE_COASTSE2,  2 },
        { TILE_COASTSW2,  2 },
        { TILE_COASTNW2,  2 },
        { TILE_FORESTN,   4 },
        { TILE_FORESTE,   4 },
        { TILE_FORESTS,   4 },
        { TILE_FORESTW,   4 },
        { TILE_FORESTNE,  4 },
        { TILE_FORESTSE,  4 },
        { TILE_FORESTSW,  4 },
        { TILE_FORESTNW,  4 },
        { TILE_FORESTNE2, 2 },
        { TILE_FORESTSE2, 2 },
        { TILE_FORESTSW2, 2 },
        { TILE_FORESTNW2, 2 },
        { TILE_ROCKN,     4 },
        { TILE_ROCKE,     4 },
        { TILE_ROCKS,     4 },
        { TILE_ROCKW,     4 },
        { TILE_ROCKNE,    4 },
        { TILE_ROCKSE,    4 },
        { TILE_ROCKSW,    4 },
        { TILE_ROCKNW,    4 },
    };
    return weights;
}

// Sprite positions (x, y) on the spritesheet, per tile type
inline const std::map<int, std::pair<int, int>>& tileSprites() {
    static const std::map<int, std::pair<int, int>> sprites = {
        { TILE_GRASS,     { 16, 0 } },
        { TILE_WATER,     { 128, 176 } },
        { TILE_FOREST,    { 16, 128 } },
        { TILE_COASTN,    { 128, 160 } },
        { TILE_COASTE,    { 144, 176 } },
        { TILE_COASTS,    { 128, 192 } },
        { TILE_COASTW,    { 112, 176 } },
        { TILE_COASTNE,   { 144, 160 } },
        { TILE_COASTSE,   { 144, 192 } },
        { TILE_COASTSW,   { 112, 192 } },
        { TILE_COASTNW,   { 112, 160 } },
        { TILE_COASTNE2,  { 176, 160 } },
        { TILE_COASTSE2,  { 176, 176 } },
        { TILE_COASTSW2,  { 160, 176 } },
        { TILE_COASTNW2,  { 160, 160 } },
        { TILE_FORESTN,   { 16, 144 } },
        { TILE_FORESTE,   { 0, 128 } },
        { TILE_FORESTS,   { 16, 112 } },
        { TILE_FORESTW,   { 32, 128 } },
        { TILE_FORESTNE,  { 0, 144 } },
        { TILE_FORESTSE,  { 0, 112 } },
        { TILE_FORESTSW,  { 32, 112 } },
        { TILE_FORESTNW,  { 32, 144 } },
        { TILE_FORESTNE2, { 96, 128 } },
        { TILE_FORESTSE2, { 96, 112 } },
        { TILE_FORESTSW2, { 112, 112 } },
        { TILE_FORESTNW2, { 112, 128 } },
        { TILE_ROCKN,     { 16, 96 } },
        { TILE_ROCKE,     { 0, 80 } },
        { TILE_ROCKS,     { 16, 64 } },
        { TILE_ROCKW,     { 32, 80 } },
        { TILE_ROCKNE,    { 0, 96 } },
        { TILE_ROCKSE,    { 0, 64 } },
        { TILE_ROCKSW,    { 32, 64 } },
        { TILE_ROCKNW,    { 32, 96 } },
    };
    return sprites;
}

// Shared random number generator (replaces Python's random module)
inline std::mt19937& rng() {
    static std::mt19937 engine{ std::random_device{}() };
    return engine;
}