// C++ conversion of WaveFunctionCollapse.py (originally written with pygame,
// here rendered with raylib).

#include "raylib.h"

#include <fcntl.h>
#include <io.h>

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <string>

#include "Config.h"
#include "DrawWorld.h"
#include "World.h"

static const bool INTERACTIVE = true;
static const bool INTERACTIVE_KEYPRESS = false;

// Entry point: creates the world, runs the wave function collapse loop,
// and renders it with raylib. Pass --record to stream frames to ffmpeg
// and produce wfc_recording.mp4.
int main(int argc, char** argv) {
    // Optional recording mode: pass --record to stream the running window to
    // ffmpeg as raw frames and produce wfc_recording.mp4 at full speed.
    bool record = false;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--record") {
            record = true;
        }
    }

    const int screenWidth = WORLD_X * TILESIZE * SCALETILE;
    const int screenHeight = WORLD_Y * TILESIZE * SCALETILE;

    InitWindow(screenWidth, screenHeight, "Wave Function Collapse");
    SetTargetFPS(60);

    World world(WORLD_X, WORLD_Y);
    DrawWorld drawWorld(world);

    // Recording bookkeeping
    FILE* videoPipe = nullptr;
    int captured = 0;
    int doneCaptures = 0;
    const int holdAfterDone = 120;  // ~2 second hold on the finished world
    const int maxCaptured = 4000;   // safety cap

    if (record) {
        std::string outputDir = std::filesystem::current_path().string();
        {
            std::string cmd =
                "D:\\ffmpeg-5.1.2\\bin\\ffmpeg.exe -y -v error"
                " -f rawvideo -pixel_format rgba"
                " -video_size " + std::to_string(screenWidth) + "x" +
                std::to_string(screenHeight) +
                " -framerate 60 -i pipe:"
                " -c:v libx264 -preset fast -crf 23 -pix_fmt yuv420p \"" +
                outputDir + "\\wfc_recording.mp4\"";
            videoPipe = _popen(cmd.c_str(), "w");
            if (videoPipe == nullptr) {
                printf("Failed to start ffmpeg; recording disabled.\n");
                record = false;
            } else {
                // Raw video data must not be mangled by text-mode newline
                // translation on Windows.
                _setmode(_fileno(videoPipe), _O_BINARY);
                printf("Recording to wfc_recording.mp4 ...\n");
            }
        }
    }

    auto startTime = std::chrono::steady_clock::now();
    bool done = false;

    if (!INTERACTIVE) {
        while (!done) {
            int result = world.waveFunctionCollapse();
            if (result == 0) {
                done = true;
            }
        }
    }

    drawWorld.update();

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            break;
        }
        if (IsKeyPressed(KEY_SPACE)) {
            if (INTERACTIVE && INTERACTIVE_KEYPRESS) {
                world.waveFunctionCollapse();
                drawWorld.update();
            }
        }

        if (INTERACTIVE && !INTERACTIVE_KEYPRESS) {
            if (!done) {
                int result = world.waveFunctionCollapse();
                if (result == 0) {
                    done = true;
                }
            }
            drawWorld.update();
        }

        drawWorld.draw();

        if (record && videoPipe != nullptr && captured < maxCaptured) {
            // Capture every frame so the video runs at the program's full
            // speed (60 fps). LoadImageFromScreen() reads the GPU framebuffer,
            // which works even though raylib renders with OpenGL.
            Image img = LoadImageFromScreen();
            std::size_t frameBytes =
                static_cast<std::size_t>(img.width) * img.height * 4;
            std::fwrite(img.data, 1, frameBytes, videoPipe);
            UnloadImage(img);
            ++captured;
            if (done) {
                ++doneCaptures;
            }
            if (done && doneCaptures >= holdAfterDone) {
                break;
            }
        }
    }

    if (record && videoPipe != nullptr) {
        std::fflush(videoPipe);
        int rc = _pclose(videoPipe);
        auto endTime = std::chrono::steady_clock::now();
        double seconds =
            std::chrono::duration<double>(endTime - startTime).count();
        printf("Recorded %d frames in %.1f seconds (%.1f fps). ffmpeg exit: %d\n",
               captured, seconds, captured / seconds, rc);
    }

    CloseWindow();
    return 0;
}