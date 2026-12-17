#include "user_interface/hud.h"
#include <FL/fl_draw.H>
#include <string>

void HUD::draw(const GameStats& stats, int windowWidth, int windowHeight) const
{
    fl_font(FL_HELVETICA_BOLD, 20);
    
    fl_color(FL_BLACK);
    std::string scoreText = "Score: " + std::to_string(stats.score);
    fl_draw(scoreText.c_str(), 20, 35);

    fl_color(FL_DARK_RED);
    fl_draw("Lives:", windowWidth - 180, 35);
    
    for (int i = 0; i < stats.lives; ++i)
    {
        fl_color(FL_RED);
        fl_rectf(windowWidth - 110 + i * 30, 18, 20, 20);
    }

    int bottomY = windowHeight - 20;

    fl_font(FL_HELVETICA, 14);
    fl_color(FL_BLACK);
    fl_draw("Move: [A/D] Turn  |  [W/Space] Jump  |  [S/Ctrl] Sit", 20, bottomY);

    int suitStartX = windowWidth - 310;
    fl_draw("Suit:", suitStartX, bottomY);

    fl_color(fl_rgb_color(255, 80, 80));
    fl_draw("[1/J] Red", suitStartX + 45, bottomY);

    fl_color(fl_rgb_color(80, 255, 120));
    fl_draw("[2/K] Green", suitStartX + 125, bottomY);

    fl_color(fl_rgb_color(90, 170, 255));
    fl_draw("[3/L] Blue", suitStartX + 218, bottomY);
}
