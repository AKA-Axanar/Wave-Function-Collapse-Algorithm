#include "World.h"

#include <algorithm>
#include <numeric>

#include "Config.h"
#include "PerlinNoise.h"

// Generates the noise map for a sizeX by sizeY world and records the
// minimum and maximum noise values for later normalization.
World::World(int sizeX, int sizeY, int64_t randomSeed) {
    generateNoiseMap(sizeX, sizeY, randomSeed);

    // Get min and max noise values
    m_minValue = m_noiseMap[0][0];
    m_maxValue = m_noiseMap[0][0];
    for (const auto& row : m_noiseMap) {
        for (double value : row) {
            m_minValue = std::min(m_minValue, value);
            m_maxValue = std::max(m_maxValue, value);
        }
    }
}

// Builds the noise map by summing four octaves of Perlin noise with
// halving amplitudes (3, 6, 12 and 24 octaves) over the world grid.
void World::generateNoiseMap(int sizeX, int sizeY, int64_t randomSeed) {
    m_noiseMap.clear();

    PerlinNoise noise1(3, randomSeed);
    PerlinNoise noise2(6, randomSeed);
    PerlinNoise noise3(12, randomSeed);
    PerlinNoise noise4(24, randomSeed);

    int xpix = sizeX + 1;
    int ypix = sizeY + 1;
    for (int j = 0; j < ypix; ++j) {
        std::vector<double> row;
        row.reserve(xpix);
        for (int i = 0; i < xpix; ++i) {
            double x = static_cast<double>(i) / xpix;
            double y = static_cast<double>(j) / ypix;
            double noiseVal = noise1.noise(x, y);
            noiseVal += 0.5 * noise2.noise(x, y);
            noiseVal += 0.25 * noise3.noise(x, y);
            noiseVal += 0.125 * noise4.noise(x, y);
            row.push_back(noiseVal);
        }
        m_noiseMap.push_back(row);
    }
}

// Returns the raw noise map as a grid of double values.
const std::vector<std::vector<double>>& World::getNoiseMap() const {
    return m_noiseMap;
}

// Converts the noise map into a terrain-type map: the weight values define
// height bands for each terrain type, and every noise value is assigned the
// first terrain type whose band it falls within.
std::vector<std::vector<int>> World::getTiledMap(
    const std::array<int, 7>& weights) const {
    int totalWeights = std::accumulate(weights.begin(), weights.end(), 0);
    double totalRange = m_maxValue - m_minValue;

    // Calculate maximum height for each terrain type, based on weight values
    std::array<double, NUM_TERRAIN_TYPES> maxTerrainHeights{};
    double previousHeight = m_minValue;
    for (int terrainType = 0; terrainType < NUM_TERRAIN_TYPES; ++terrainType) {
        double height = totalRange *
                            (static_cast<double>(weights[terrainType]) /
                             totalWeights) +
                        previousHeight;
        maxTerrainHeights[terrainType] = height;
        previousHeight = height;
    }
    maxTerrainHeights[SNOW] = m_maxValue;

    std::vector<std::vector<int>> mapInt;
    mapInt.reserve(m_noiseMap.size());
    for (const auto& row : m_noiseMap) {
        std::vector<int> mapRow;
        mapRow.reserve(row.size());
        for (double value : row) {
            bool matched = false;
            for (int terrainType : ALL_TERRAIN_TYPES) {
                if (value <= maxTerrainHeights[terrainType]) {
                    mapRow.push_back(terrainType);
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                mapRow.push_back(SNOW);
            }
        }
        mapInt.push_back(mapRow);
    }

    return mapInt;
}