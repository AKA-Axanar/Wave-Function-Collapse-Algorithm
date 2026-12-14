#pragma once

#include <array>
#include <cstdint>
#include <vector>

// C++ conversion of the Python project's world.py
class World {
public:
    World(int sizeX, int sizeY, int64_t randomSeed);

    const std::vector<std::vector<double>>& getNoiseMap() const;

    // Convert the noise map to a terrain type map using the given
    // weights (one weight per terrain type, in ALL_TERRAIN_TYPES order)
    std::vector<std::vector<int>> getTiledMap(
        const std::array<int, 7>& weights) const;

private:
    void generateNoiseMap(int sizeX, int sizeY, int64_t randomSeed);

    std::vector<std::vector<double>> m_noiseMap;
    double m_minValue = 0.0;
    double m_maxValue = 0.0;
};