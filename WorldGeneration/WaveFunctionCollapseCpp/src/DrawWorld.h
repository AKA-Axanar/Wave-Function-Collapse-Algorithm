#pragma once

#include "raylib.h"

#include "World.h"

class DrawWorld {
public:
    explicit DrawWorld(World& world);
    ~DrawWorld();

    void update();
    void draw();

private:
    void drawSprite(int tileType, float destX, float destY);

    World& m_world;
    Texture2D m_spritesheet;
    RenderTexture2D m_worldSurface;
    Font m_font;
};