#pragma once
#include "user_interface/game_state.h"

class HUD
{
public:
    void draw(const GameStats& stats, int windowWidth) const;
};
