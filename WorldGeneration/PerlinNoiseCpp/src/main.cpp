// C++ conversion of the Python PerlinNoise project (originally written with
// pygame, here rendered with raylib). Mirrors PerlinNoise.py and
// test_generate_world.py: a series of static worlds (wait for a key between
// them) followed by "emerge" animations that grow and shrink the terrain
// weights one step per frame.

#include <array>
#include <vector>

#include "Config.h"
#include "World.h"
#include "WorldDrawer.h"

struct Scene {
    std::array<int, NUM_TERRAIN_TYPES> weights;
    int seed;
    bool emerge;
};

// State of one emerge animation (see test_emerge in the Python project)
struct EmergeState {
    std::array<int, NUM_TERRAIN_TYPES> weights;
    std::array<int, NUM_TERRAIN_TYPES> target;
    std::array<int, NUM_TERRAIN_TYPES> target2;
    int phase = 0;  // 0 = growing, 1 = shrinking, 2 = done
};

// Advance the emerge animation by one weight step, mirroring the Python
// while loops: grow the first terrain type below its target, then shrink
// the first terrain type above the recomputed target.
static void emergeStep(EmergeState& state) {
    if (state.phase == 0) {
        bool done = true;
        for (int t = 0; t < NUM_TERRAIN_TYPES; ++t) {
            if (state.weights[t] < state.target[t]) {
                state.weights[t] += 1;
                done = false;
                break;
            }
        }
        if (done) {
            state.target2 = state.weights;
            state.target2[OCEAN3] = state.weights[OCEAN3] - 1;
            for (int t = 1; t < NUM_TERRAIN_TYPES; ++t) {
                state.target2[t] = 0;
            }
            state.phase = 1;
        }
    } else if (state.phase == 1) {
        bool done = true;
        for (int t = NUM_TERRAIN_TYPES - 1; t >= 0; --t) {
            if (state.weights[t] >= state.target2[t] && state.weights[t] > 0) {
                state.weights[t] -= 1;
                done = false;
                break;
            }
        }
        if (done) {
            state.phase = 2;
        }
    }
}

// Entry point: steps through the scene list, drawing each static world and
// running the emerge animations, then holds the final frame until the user
// closes the window or presses a key.
int main() {
    // The order of the scenes matches PerlinNoise.py
    std::vector<Scene> scenes = {
        { WEIGHTS1, 21, false },
        { WEIGHTS1, 28, false },
        { WEIGHTS2, 7, false },
        { WEIGHTS2, 8, false },
        { WEIGHTS3, 16, false },
        { WEIGHTS3, 14, false },
        { WEIGHTS1, 21, true },
        { WEIGHTS2, 7, true },
        { WEIGHTS3, 16, true },
        { WEIGHTS1, 28, true },
        { WEIGHTS2, 8, true },
        { WEIGHTS3, 14, true },
    };

    WorldDrawer drawer;
    std::vector<std::vector<int>> lastTileMap;

    for (const Scene& scene : scenes) {
        World world(WORLD_X, WORLD_Y, scene.seed);

        if (!scene.emerge) {
            // test_generate_world: draw the map and wait for a key. SPACE
            // toggles between the tiles and the greyscale noise map.
            lastTileMap = world.getTiledMap(scene.weights);
            if (drawer.waitForKey(lastTileMap, world.getNoiseMap())) {
                break;
            }
        } else {
            // test_emerge: animate the weights, one step per frame
            EmergeState state;
            state.target = scene.weights;
            state.weights = { scene.weights[OCEAN3] - 1, 0, 0, 0, 0, 0, 0 };
            state.phase = 0;

            bool quit = false;
            while (state.phase < 2 && !quit) {
                lastTileMap = world.getTiledMap(state.weights);
                drawer.draw(lastTileMap);
                emergeStep(state);
                quit = drawer.shouldQuit();
                WaitTime(1.0f / 60.0f);
            }
            if (quit) {
                break;
            }
        }
    }

    // Hold the last frame until the user closes the window or presses a key
    // (the Python script simply exits here).
    if (!lastTileMap.empty() && !WindowShouldClose()) {
        drawer.waitForKey(lastTileMap);
    }

    CloseWindow();
    return 0;
}