#pragma once

#include <cstdint>
#include <map>
#include <utility>

// C++ reimplementation of the Python "perlin_noise" PyPI package
// (https://pypi.org/project/perlin-noise/), used by the original
// world.py. The random number generation matches CPython's random
// module (MT19937 with init_genrand seeding and genrand_res53 output)
// so the same seed produces the same noise values as the Python code.

// A random gradient vector at an integer lattice point, mirroring the
// package's RandVec class.
class RandVec {
public:
    RandVec(int coordX, int coordY, int64_t seed);

    // Weighted contribution of this vector to the noise value at
    // the given (scaled) coordinates.
    double getWeightedVal(double coordX, double coordY) const;

private:
    int m_coordX;
    int m_coordY;
    double m_vecX;
    double m_vecY;
};

class PerlinNoise {
public:
    explicit PerlinNoise(int octaves, int64_t seed);

    // Noise value at the given position in [0, 1] range, mirroring
    // PerlinNoise.__call__([x, y]).
    double noise(double x, double y) const;

private:
    const RandVec& corner(int coordX, int coordY) const;

    int m_octaves;
    int64_t m_seed;
    mutable std::map<std::pair<int, int>, RandVec> m_cache;
};