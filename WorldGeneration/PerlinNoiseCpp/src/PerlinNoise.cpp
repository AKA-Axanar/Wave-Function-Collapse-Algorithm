#include "PerlinNoise.h"

#include <cmath>
#include <vector>

namespace {

// Minimal MT19937 matching CPython's random module
// (Modules/_randommodule.c): integer seeds are split into 32-bit
// little-endian chunks and fed through init_by_array, output uses
// genrand_uint32 with the CPython tempering constants, and
// random()/uniform() use the 53-bit resolution formula.
class PyRandom {
public:
    // Seeds the generator the way CPython's random_seed() does: the
    // absolute value of the seed is split into 32-bit chunks and fed
    // through init_by_array.
    explicit PyRandom(int64_t seed) : m_index(624) {
        // random_seed(): absolute value, split into 32-bit chunks
        std::vector<uint32_t> key;
        uint64_t value = static_cast<uint64_t>(std::llabs(seed));
        if (value == 0) {
            key.push_back(0);
        }
        while (value != 0) {
            key.push_back(static_cast<uint32_t>(value & 0xFFFFFFFFu));
            value >>= 32;
        }
        initByArray(key);
    }

    // random.random()
    double nextDouble() {
        uint32_t a = genrandUint32() >> 5;
        uint32_t b = genrandUint32() >> 6;
        return (a * 67108864.0 + b) * (1.0 / 9007199254740992.0);
    }

    // random.uniform(a, b)
    double uniform(double low, double high) {
        return low + (high - low) * nextDouble();
    }

private:
    // Initializes the state array from a single 32-bit seed value.
    void initGenrand(uint32_t s) {
        m_state[0] = s;
        for (int i = 1; i < 624; ++i) {
            uint32_t prev = m_state[i - 1];
            m_state[i] = 1812433253u * (prev ^ (prev >> 30)) + i;
        }
        m_index = 624;
    }

    // Initializes the state array from an array of key values, mixing the
    // key into the state with the standard MT19937 init_by_array algorithm.
    void initByArray(const std::vector<uint32_t>& key) {
        initGenrand(19650218u);
        size_t i = 1;
        size_t j = 0;
        size_t k = key.size() > 624 ? key.size() : 624;
        for (; k != 0; --k) {
            m_state[i] = (m_state[i] ^
                          ((m_state[i - 1] ^ (m_state[i - 1] >> 30)) * 1664525u)) +
                         key[j] + static_cast<uint32_t>(j);
            ++i;
            ++j;
            if (i >= 624) {
                m_state[0] = m_state[623];
                i = 1;
            }
            if (j >= key.size()) {
                j = 0;
            }
        }
        for (k = 623; k != 0; --k) {
            m_state[i] = (m_state[i] ^
                          ((m_state[i - 1] ^ (m_state[i - 1] >> 30)) * 1566083941u)) -
                         static_cast<uint32_t>(i);
            ++i;
            if (i >= 624) {
                m_state[0] = m_state[623];
                i = 1;
            }
        }
        m_state[0] = 0x80000000u;  // MSB is 1; assuring non-zero initial array
        m_index = 624;
    }

    // Regenerates the 624-word state array from the previous state.
    void twist() {
        for (int i = 0; i < 624; ++i) {
            uint32_t y = (m_state[i] & 0x80000000u) |
                         (m_state[(i + 1) % 624] & 0x7fffffffu);
            uint32_t next = m_state[(i + 397) % 624] ^ (y >> 1);
            if (y & 1u) {
                next ^= 0x9908b0dfu;
            }
            m_state[i] = next;
        }
        m_index = 0;
    }

    // Generates one tempered 32-bit random number, twisting the state
    // first when the cached state is exhausted.
    uint32_t genrandUint32() {
        if (m_index >= 624) {
            twist();
        }
        uint32_t y = m_state[m_index++];
        y ^= y >> 11;
        y ^= (y << 7) & 0x9d2c5680u;
        y ^= (y << 15) & 0xefc60000u;
        y ^= y >> 18;
        return y;
    }

    uint32_t m_state[624];
    int m_index;
};

// tools.sample_vector: normalized random vector of the given size
std::pair<double, double> sampleVector2D(int64_t seed) {
    PyRandom rng(seed);
    return { rng.uniform(-1.0, 1.0), rng.uniform(-1.0, 1.0) };
}

// tools.fade: smoothing of [0, 1] values
double fade(double value) {
    double v2 = value * value;
    double v3 = v2 * value;
    double v4 = v3 * value;
    double v5 = v4 * value;
    return 6.0 * v5 - 15.0 * v4 + 10.0 * v3;
}

// tools.hasher: hashes 2D integer coordinates to an integer seed
int64_t hasher(int coordX, int coordY) {
    int64_t value = std::llabs(1 * static_cast<int64_t>(coordX) +
                               10 * static_cast<int64_t>(coordY) + 1);
    return value < 1 ? 1 : value;
}

}  // namespace

// Builds a gradient vector at lattice point (coordX, coordY) using a
// random unit-length direction derived from the given seed.
RandVec::RandVec(int coordX, int coordY, int64_t seed)
    : m_coordX(coordX), m_coordY(coordY) {
    std::pair<double, double> vec = sampleVector2D(seed);
    m_vecX = vec.first;
    m_vecY = vec.second;
}

// Returns the dot product of this gradient vector with the distance to
// (coordX, coordY), weighted by the fade function on both axes.
double RandVec::getWeightedVal(double coordX, double coordY) const {
    double distX = coordX - m_coordX;
    double distY = coordY - m_coordY;
    double weight = fade(1.0 - std::fabs(distX)) *
                    fade(1.0 - std::fabs(distY));
    return weight * (m_vecX * distX + m_vecY * distY);
}

// Stores the octave count and seed used for all noise evaluations.
PerlinNoise::PerlinNoise(int octaves, int64_t seed)
    : m_octaves(octaves), m_seed(seed) {
}

// Returns the cached gradient vector for the lattice point (coordX, coordY),
// creating and caching it on first access.
const RandVec& PerlinNoise::corner(int coordX, int coordY) const {
    auto key = std::make_pair(coordX, coordY);
    auto it = m_cache.find(key);
    if (it == m_cache.end()) {
        it = m_cache.emplace(key, RandVec(coordX, coordY,
                                          m_seed * hasher(coordX, coordY)))
                 .first;
    }
    return it->second;
}

// Evaluates the Perlin noise value at (x, y) by interpolating the weighted
// contributions of the four surrounding lattice points.
double PerlinNoise::noise(double x, double y) const {
    // Scale coordinates by the octave count, then sum the weighted
    // contributions of the four lattice points surrounding the query.
    double scaledX = x * m_octaves;
    double scaledY = y * m_octaves;
    int baseX = static_cast<int>(std::floor(scaledX));
    int baseY = static_cast<int>(std::floor(scaledY));

    double sum = 0.0;
    for (int dx = 0; dx <= 1; ++dx) {
        for (int dy = 0; dy <= 1; ++dy) {
            sum += corner(baseX + dx, baseY + dy).getWeightedVal(scaledX, scaledY);
        }
    }
    return sum;
}