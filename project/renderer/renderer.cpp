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
    // цвет зависит от стойки
    if (p.isJumping()) fl_color(120, 220, 120);
    else if (p.isSitting()) fl_color(220, 200, 100);
    else fl_color(200, 200, 220);

    fl_rectf((int)p.posX(), (int)p.posY(), (int)p.width(), (int)p.height());

    // "глаз" — показывает направление
    fl_color(20, 20, 20);
    double eyeX = (p.direction() == Direction::Right)
                  ? p.posX() + p.width() * 0.65
                  : p.posX() + p.width() * 0.15;
    double eyeY = p.posY() + p.height() * 0.2;
    fl_rectf((int)eyeX, (int)eyeY, 10, 10);
}

void Renderer::drawObstacles(const Spawner& s)
{
    for (const auto& o : s.projectiles())
    {
        if (o.line() == 0) fl_color(220, 80, 80);   // низ — красный
        else if (o.line() == 1) fl_color(80, 200, 80);   // середина — зелёный
        else fl_color(80, 120, 220);  // верх — синий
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