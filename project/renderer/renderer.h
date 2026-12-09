#pragma once
#include "../game/game.h"

namespace Renderer {
    void drawBackground();
    void drawLines();
    void drawPlayer(const Player& p);
    void drawObstacles(const Spawner& s);
    void drawWorld(const Game& g);
}