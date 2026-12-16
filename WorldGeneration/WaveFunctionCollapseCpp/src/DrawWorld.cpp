#include "DrawWorld.h"

#include <filesystem>
#include <string>

#include "Config.h"

// pygame color names used in the original script
// (prefixed to avoid clashing with raylib's color macros such as GREEN)
static const Color TEXT_DARKGREY = { 169, 169, 169, 255 };
static const Color TEXT_GREY = { 128, 128, 128, 255 };
static const Color TEXT_GREEN = { 0, 128, 0, 255 };

// Resolves an asset path (relative to the folder containing the Assets
// directory) regardless of the current working directory by walking up the
// parent directories until one contains the asset. This works both when
// launched from the project folder (VS F5) and when the exe is run directly
// from vs-build/Win32/<Config>.
static std::string resolveAssetPath(const char* relativePath) {
    std::filesystem::path dir = std::filesystem::current_path();
    for (int i = 0; i < 8 && !dir.empty(); ++i, dir = dir.parent_path()) {
        std::filesystem::path candidate = dir / relativePath;
        if (FileExists(candidate.string().c_str())) {
            return candidate.string();
        }
    }
    return relativePath; // last resort; raylib will report the failure
}

// Loads the spritesheet, the UI font, and creates the off-screen render
// texture used to compose the world before it is presented.
DrawWorld::DrawWorld(World& world)
    : m_world(world) {
    m_spritesheet = LoadTexture(resolveAssetPath(SPRITESHEET_PATH).c_str());
    m_font = LoadFont(resolveAssetPath(FONT_PATH).c_str());
    m_worldSurface = LoadRenderTexture(WORLD_X * TILESIZE * SCALETILE,
                                       WORLD_Y * TILESIZE * SCALETILE);
}

// Releases the spritesheet texture, the font, and the world render texture.
DrawWorld::~DrawWorld() {
    UnloadTexture(m_spritesheet);
    UnloadFont(m_font);
    UnloadRenderTexture(m_worldSurface);
}

// Draws the sprite for the given tile type from the spritesheet at the
// specified destination position, scaled by SCALETILE.
void DrawWorld::drawSprite(int tileType, float destX, float destY) {
    std::pair<int, int> pos = tileSprites().at(tileType);

    Rectangle source = {
        static_cast<float>(pos.first),
        static_cast<float>(pos.second),
        static_cast<float>(TILESIZE),
        static_cast<float>(TILESIZE)
    };
    Rectangle dest = {
        destX,
        destY,
        static_cast<float>(TILESIZE * SCALETILE),
        static_cast<float>(TILESIZE * SCALETILE)
    };
    Vector2 origin = { 0.0f, 0.0f };
    DrawTexturePro(m_spritesheet, source, dest, origin, 0.0f, WHITE);
}

// Redraws the world into the off-screen render texture: collapsed tiles
// show their sprite (or entropy number while still unresolved), with the
// lowest-entropy tiles highlighted in green.
void DrawWorld::update() {
    int lowestEntropy = m_world.getLowestEntropy();

    BeginTextureMode(m_worldSurface);
    ClearBackground(BLACK);

    for (int y = 0; y < WORLD_Y; ++y) {
        for (int x = 0; x < WORLD_X; ++x) {
            int tileEntropy = m_world.getEntropy(x, y);
            int tileType = m_world.getType(x, y);
            float destX = static_cast<float>(x * TILESIZE * SCALETILE);
            float destY = static_cast<float>(y * TILESIZE * SCALETILE);

            if (tileEntropy > 0) {
                std::string text = std::to_string(tileEntropy);
                if (tileEntropy == 27) {
                    DrawText(text.c_str(),
                             static_cast<int>(destX + 3 * SCALETILE),
                             static_cast<int>(destY + 3 * SCALETILE),
                             8 * SCALETILE, TEXT_DARKGREY);
                } else if (tileEntropy >= 10) {
                    DrawText(text.c_str(),
                             static_cast<int>(destX + 2 * SCALETILE),
                             static_cast<int>(destY + 3 * SCALETILE),
                             11 * SCALETILE, TEXT_GREY);
                } else {
                    Color color = (tileEntropy == lowestEntropy) ? TEXT_GREEN : WHITE;
                    DrawText(text.c_str(),
                             static_cast<int>(destX + 4 * SCALETILE),
                             static_cast<int>(destY + 1 * SCALETILE),
                             14 * SCALETILE, color);
                }
            } else if (tileType < TILE_FORESTN) {
                drawSprite(tileType, destX, destY);
            } else {
                // Forest needs a grass tile to be drawn first
                drawSprite(TILE_GRASS, destX, destY);
                drawSprite(tileType, destX, destY);
            }
        }
    }

    EndTextureMode();
}

// Presents the composed world render texture to the screen.
void DrawWorld::draw() {
    BeginDrawing();
    ClearBackground(BLACK);

    // Render textures are stored upside down, hence the negative height
    Rectangle source = {
        0.0f,
        0.0f,
        static_cast<float>(m_worldSurface.texture.width),
        -static_cast<float>(m_worldSurface.texture.height)
    };
    Rectangle dest = {
        0.0f,
        0.0f,
        static_cast<float>(WORLD_X * TILESIZE * SCALETILE),
        static_cast<float>(WORLD_Y * TILESIZE * SCALETILE)
    };
    Vector2 origin = { 0.0f, 0.0f };
    DrawTexturePro(m_worldSurface.texture, source, dest, origin, 0.0f, WHITE);

    // Hover inspection: once the world is fully collapsed, hovering over a
    // tile outlines it with a 1-pixel red square and shows a popup with the
    // TileType name near the mouse cursor.
    if (m_world.isCollapsed()) {
        Vector2 mouse = GetMousePosition();
        const float tileW = static_cast<float>(TILESIZE * SCALETILE);
        int tileX = static_cast<int>(mouse.x) / static_cast<int>(tileW);
        int tileY = static_cast<int>(mouse.y) / static_cast<int>(tileW);

        if (tileX >= 0 && tileX < WORLD_X && tileY >= 0 && tileY < WORLD_Y) {
            Rectangle tileRect = { tileX * tileW, tileY * tileW, tileW, tileW };
            DrawRectangleLinesEx(tileRect, 1.0f, RED);

            std::string name =
                tileTypeName(static_cast<TileType>(m_world.getType(tileX, tileY)));
            const float textSize = 20.0f;
            Vector2 textMeasure =
                MeasureTextEx(m_font, name.c_str(), textSize, 1.0f);
            int textWidth = static_cast<int>(textMeasure.x);
            int textHeight = static_cast<int>(textMeasure.y);

            // Position the popup just below/right of the cursor, flipping to
            // the other side when it would run off the window.
            int popupX = static_cast<int>(mouse.x) + 12;
            int popupY = static_cast<int>(mouse.y) + 12;
            if (popupX + textWidth + 8 > GetScreenWidth()) {
                popupX = static_cast<int>(mouse.x) - textWidth - 20;
            }
            if (popupY + textHeight + 8 > GetScreenHeight()) {
                popupY = static_cast<int>(mouse.y) - textHeight - 20;
            }

            DrawRectangle(popupX - 4, popupY - 4, textWidth + 8, textHeight + 8,
                          Fade(BLACK, 0.8f));
            DrawRectangleLines(popupX - 4, popupY - 4, textWidth + 8,
                               textHeight + 8, RED);
            DrawTextEx(m_font, name.c_str(),
                       { static_cast<float>(popupX), static_cast<float>(popupY) },
                       textSize, 1.0f, WHITE);
        }
    }

    EndDrawing();
}