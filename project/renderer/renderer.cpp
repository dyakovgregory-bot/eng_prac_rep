#include "renderer/renderer.h"
#include "game_cycle/constants.h"
#include <FL/fl_draw.H>

void Renderer::drawBackground()
{
    fl_color(30, 30, 50);
    fl_rectf(0, 0, Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT);
}

void Renderer::drawLines()
{
    fl_color(80, 80, 120);
    fl_line_style(FL_SOLID, 2);
    fl_line(0, Config::LINE_TOP_Y, Config::WINDOW_WIDTH, Config::LINE_TOP_Y);
    fl_line(0, Config::LINE_MIDDLE_Y, Config::WINDOW_WIDTH, Config::LINE_MIDDLE_Y);
    fl_line(0, Config::LINE_BOTTOM_Y, Config::WINDOW_WIDTH, Config::LINE_BOTTOM_Y);
    fl_line_style(FL_SOLID, 0);
}

void Renderer::drawPlayer(const Player& p)
{
    int x = (int)p.posX();
    int y = (int)p.posY();
    int w = (int)p.width();
    int h = (int)p.height();

     // 1. Базовый цвет тела персонажа
    if (p.isJumping())      fl_color(180, 240, 180);
    else if (p.isSitting()) fl_color(240, 220, 140);
    else                    fl_color(200, 200, 220);

    fl_rectf(x, y, w, h);

    // 2. Постоянная цветная окантовка текущей формы
    if (p.form() == FormColor::Red)        fl_color(255, 60, 60);   // красный
    else if (p.form() == FormColor::Green) fl_color(60, 255, 100);  // зелёный
    else                                   fl_color(70, 150, 255);  // синий

    fl_line_style(FL_SOLID, 5);
    fl_rect(x - 2, y - 2, w + 4, h + 4);
    fl_line_style(FL_SOLID, 0);

    // 3. "Глаз" — показывает направление взгляда
    fl_color(20, 20, 20);
    double eyeX = (p.direction() == Direction::Right)
                ? x + w * 0.65
                : x + w * 0.15;
    double eyeY = y + 20;
    fl_rectf((int)eyeX, (int)eyeY, 10, 10);
}

void Renderer::drawObstacles(const Spawner& s)
{
    
    for (const auto& o : s.projectiles())
    {
        if (o.blocked()) continue;
        if (o.color() == ProjColor::Red)        fl_color(255, 60, 60);   // красный
        else if (o.color() == ProjColor::Green) fl_color(60, 255, 100);  // зелёный
        else                                    fl_color(70, 150, 255);  // синий
        fl_rectf((int)o.posX(), (int)o.posY(), (int)o.width(), (int)o.height());
    }
}

void Renderer::drawWorld(const Game& g)
{
    drawBackground();
    drawLines();
    drawObstacles(g.spawner());
    drawPlayer(g.player());
}