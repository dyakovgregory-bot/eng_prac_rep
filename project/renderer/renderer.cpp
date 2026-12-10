#include "renderer/renderer.h"
#include "game_cycle/constants.h"
#include <FL/fl_draw.H>
#include <FL/Fl_PNG_Image.H>
#include <memory>
#include <iostream>

namespace {
    // Структура для хранения загруженных спрайтов в памяти (загружаются 1 раз)
    struct PlayerSprites {
        std::unique_ptr<Fl_PNG_Image> standLeft;
        std::unique_ptr<Fl_PNG_Image> standRight;
        std::unique_ptr<Fl_PNG_Image> crouchLeft;
        std::unique_ptr<Fl_PNG_Image> crouchRight;
        bool loaded = false;

        void init() {
            if (loaded) return;
            standLeft   = std::make_unique<Fl_PNG_Image>("import/player_stand_left.png");
            standRight  = std::make_unique<Fl_PNG_Image>("import/player_stand_right.png");
            crouchLeft  = std::make_unique<Fl_PNG_Image>("import/player_crouch_left.png");
            crouchRight = std::make_unique<Fl_PNG_Image>("import/player_crouch_right.png");
            loaded = true;
        }
    };

    PlayerSprites sprites;
}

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
    sprites.init(); // Загрузит картинки только при самом первом кадре

    int x = (int)p.posX();
    int y = (int)p.posY();
    int w = (int)p.width();
    int h = (int)p.height();

    // 1. Рисуем многослойную цветную ауру защитного костюма под персонажем
    Fl_Color mainColor, glowColor;
    if (p.form() == FormColor::Red) {
        mainColor = fl_rgb_color(255, 60, 60);
        glowColor = fl_rgb_color(140, 25, 35);
    } else if (p.form() == FormColor::Green) {
        mainColor = fl_rgb_color(60, 255, 100);
        glowColor = fl_rgb_color(25, 130, 55);
    } else {
        mainColor = fl_rgb_color(70, 150, 255);
        glowColor = fl_rgb_color(30, 65, 140);
    }

    // Внешнее мягкое свечение ауры (овал вокруг персонажа)
    fl_color(glowColor);
    fl_pie(x - 14, y - 10, w + 28, h + 20, 0, 360);

    // Внутренний яркий контур энергетического щита
    fl_color(mainColor);
    fl_line_style(FL_SOLID, 3);
    fl_arc(x - 8, y - 5, w + 16, h + 10, 0, 360);
    fl_line_style(FL_SOLID, 0);

    // 2. Выбираем нужный спрайт (стойка или сгруппированный для прыжка/приседа)
    bool isActionPose = p.isSitting() || p.isJumping();
    bool isRight = (p.direction() == Direction::Right);

    Fl_PNG_Image* currentImg = nullptr;
    if (isActionPose) {
        currentImg = isRight ? sprites.crouchRight.get() : sprites.crouchLeft.get();
    } else {
        currentImg = isRight ? sprites.standRight.get() : sprites.standLeft.get();
    }

    // 3. Отрисовываем спрайт (с подгонкой размера под хитбокс, если w/h != 128)
    if (currentImg && currentImg->w() > 0) {
        if (currentImg->w() == w && currentImg->h() == h) {
            currentImg->draw(x, y);
        } else {
            // Масштабируем под текущую высоту (например, при приседе) и удаляем временную копию
            std::unique_ptr<Fl_Image> scaled(currentImg->copy(w, h));
            scaled->draw(x, y);
        }
    } else {
        // Запасной вариант (если забыли положить PNG в папку assets)
        std::cout << "png not found!" << "\n";
        fl_color(200, 200, 220);
        fl_rectf(x, y, w, h);
    }
}

void Renderer::drawObstacles(const Spawner& s)
{
    for (const auto& o : s.projectiles())
    {
        if (o.blocked()) continue;
        if (o.color() == ProjColor::Red)        fl_color(255, 60, 60);
        else if (o.color() == ProjColor::Green) fl_color(60, 255, 100);
        else                                    fl_color(70, 150, 255);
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
