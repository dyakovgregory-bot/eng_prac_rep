#include "user_interface/hud.h"
#include <FL/fl_draw.H>
#include <string>

void HUD::draw(const GameStats& stats, int windowWidth) const
{
    fl_font(FL_HELVETICA_BOLD, 20);
    
    // 1. Отрисовка счёта (слева сверху)
    fl_color(FL_BLACK);
    std::string scoreText = "Score: " + std::to_string(stats.score);
    fl_draw(scoreText.c_str(), 20, 35);

    // 2. Отрисовка жизней (справа сверху в виде красных квадратов/сердец)
    fl_color(FL_DARK_RED);
    fl_draw("Lives:", windowWidth - 180, 35);
    
    for (int i = 0; i < stats.lives; ++i)
    {
        fl_color(FL_RED);
        fl_rectf(windowWidth - 110 + i * 30, 18, 20, 20);
    }
}
