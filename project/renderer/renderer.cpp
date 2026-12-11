#include "renderer/renderer.h"
#include "game_cycle/constants.h"
#include <FL/fl_draw.H>
#include <FL/Fl_PNG_Image.H>
#include <memory>

namespace
{
    struct SpriteBank
    {
        std::unique_ptr<Fl_PNG_Image> standLeft;
        std::unique_ptr<Fl_PNG_Image> standRight;
        std::unique_ptr<Fl_PNG_Image> crouchLeft;
        std::unique_ptr<Fl_PNG_Image> crouchRight;

        // Projectile skins: [3 colors: Red = 0, Green = 1, Blue = 2][3 skins: 0, 1, 2]
        std::unique_ptr<Fl_PNG_Image> projSkins[3][3];

        bool loaded = false;

        void init()
        {
            if (loaded) return;

            standLeft = std::make_unique<Fl_PNG_Image>("import/player_stand_left.png");
            standRight = std::make_unique<Fl_PNG_Image>("import/player_stand_right.png");
            crouchLeft = std::make_unique<Fl_PNG_Image>("import/player_crouch_left.png");
            crouchRight = std::make_unique<Fl_PNG_Image>("import/player_crouch_right.png");

            projSkins[0][0] = std::make_unique<Fl_PNG_Image>("import/matrix_tag.png");
            projSkins[0][1] = std::make_unique<Fl_PNG_Image>("import/integral_tag.png");
            projSkins[0][2] = std::make_unique<Fl_PNG_Image>("import/sin_tag.png");

            projSkins[1][0] = std::make_unique<Fl_PNG_Image>("import/c++_tag_fixed.png");
            projSkins[1][1] = std::make_unique<Fl_PNG_Image>("import/java_tag_fixed.png");
            projSkins[1][2] = std::make_unique<Fl_PNG_Image>("import/python_tag_fixed.png");

            projSkins[2][0] = std::make_unique<Fl_PNG_Image>("import/atom_tag_fixed.png");
            projSkins[2][1] = std::make_unique<Fl_PNG_Image>("import/oscilloscope_tag_fixed.png");
            projSkins[2][2] = std::make_unique<Fl_PNG_Image>("import/test_tube_tag_fixed.png");

            loaded = true;
        }
    };

    SpriteBank sprites;

    void drawColorAura(int x, int y, int w, int h, Fl_Color mainColor, Fl_Color glowColor)
    {
        fl_color(glowColor);
        fl_pie(x - 10, y - 10, w + 20, h + 20, 0, 360);

        fl_color(mainColor);
        fl_line_style(FL_SOLID, 3);
        fl_arc(x - 5, y - 5, w + 10, h + 10, 0, 360);
        fl_line_style(FL_SOLID, 0);
    }
}

void Renderer::drawBackground()
{
    fl_color(148, 195, 209);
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
    sprites.init();

    int x = (int)p.posX();
    int y = (int)p.posY();
    int w = (int)p.width();
    int h = (int)p.height();

    Fl_Color mainColor, glowColor;
    if (p.form() == FormColor::Red)
    {
        mainColor = fl_rgb_color(140, 25, 35);
        glowColor = fl_rgb_color(255, 60, 60);
    }
    else if (p.form() == FormColor::Green)
    {
        mainColor = fl_rgb_color(25, 130, 55);
        glowColor = fl_rgb_color(0, 255, 26);
    }
    else
    {
        mainColor = fl_rgb_color(30, 65, 140);
        glowColor = fl_rgb_color(70, 150, 255);
    }
    drawColorAura(x, y, w, h, mainColor, glowColor);

    bool isActionPose = p.isSitting() || p.isJumping();
    bool isRight = (p.direction() == Direction::Right);

    Fl_PNG_Image* currentImg = nullptr;
    if (isActionPose)
    {
        currentImg = isRight ? sprites.crouchRight.get() : sprites.crouchLeft.get();
    }
    else
    {
        currentImg = isRight ? sprites.standRight.get() : sprites.standLeft.get();
    }

    if (currentImg && currentImg->w() > 0)
    {
        if (currentImg->w() == w && currentImg->h() == h)
        {
            currentImg->draw(x, y);
        }
        else
        {
            std::unique_ptr<Fl_Image> scaled(currentImg->copy(w, h));
            scaled->draw(x, y);
        }
    }
    else
    {
        fl_color(200, 200, 220);
        fl_rectf(x, y, w, h);
    }
}

void Renderer::drawObstacles(const Spawner& s)
{
    sprites.init();

    for (const auto& o : s.projectiles())
    {
        if (o.blocked()) continue;

        int x = (int)o.posX();
        int y = (int)o.posY();
        int w = (int)o.width();
        int h = (int)o.height();

        int colorIdx = 0;
        Fl_Color mainColor, glowColor;

        if (o.color() == ProjColor::Red)
        {
            colorIdx = 0;
            mainColor = fl_rgb_color(140, 25, 35);
            glowColor = fl_rgb_color(255, 60, 60);
        }
        else if (o.color() == ProjColor::Green)
        {
            colorIdx = 1;
            mainColor = fl_rgb_color(25, 130, 55);
            glowColor = fl_rgb_color(0, 255, 26);
        }
        else
        {
            colorIdx = 2;
            mainColor = fl_rgb_color(30, 65, 140);
            glowColor = fl_rgb_color(70, 150, 255);
        }

        drawColorAura(x, y, w, h, mainColor, glowColor);

        int skinIdx = o.skinIndex() % 3;
        if (skinIdx < 0) skinIdx = 0;

        Fl_PNG_Image* skinImg = sprites.projSkins[colorIdx][skinIdx].get();

        if (skinImg && skinImg->w() > 0)
        {
            if (skinImg->w() == w && skinImg->h() == h)
            {
                skinImg->draw(x, y);
            }
            else
            {
                int pad = 8;
                std::unique_ptr<Fl_Image> scaled(skinImg->copy(w - pad * 2, h - pad * 2));
                scaled->draw(x + pad, y + pad);
            }
        }
        else
        {
            fl_color(mainColor);
            fl_rectf(x, y, w, h);
        }
    }
}

void Renderer::drawWorld(const Game& g)
{
    drawBackground();
    drawLines();
    drawObstacles(g.spawner());
    drawPlayer(g.player());
}
