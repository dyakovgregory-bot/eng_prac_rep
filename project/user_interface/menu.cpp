#include "user_interface/menu.h"
#include <FL/fl_draw.H>
#include <string>

void Menu::drawOverlay(int w, int h) const
{
    // Полупрозрачная (или тёмная) подложка поверх игры
    fl_color(fl_rgb_color(30, 30, 40));
    fl_rectf(w / 2 - 200, h / 2 - 150, 400, 300);
    
    fl_color(FL_WHITE);
    fl_rect(w / 2 - 200, h / 2 - 150, 400, 300);
}

void Menu::drawButton(const char* label, int w, int yPos)
{
    btnX = w / 2 - btnW / 2;
    btnY = yPos;

    // Фон кнопки
    fl_color(fl_rgb_color(70, 130, 180));
    fl_rectf(btnX, btnY, btnW, btnH);

    // Текст на кнопке
    fl_color(FL_WHITE);
    fl_font(FL_HELVETICA_BOLD, 18);
    fl_draw(label, btnX, btnY, btnW, btnH, FL_ALIGN_CENTER);
}

void Menu::drawStartMenu(int w, int h)
{
    drawOverlay(w, h);

    fl_color(FL_WHITE);
    fl_font(FL_HELVETICA_BOLD, 28);
    fl_draw("DEFENSE RUNNER", 0, h / 2 - 100, w, 40, FL_ALIGN_CENTER);

    fl_font(FL_HELVETICA, 16);
    fl_draw("Press ENTER or click below", 0, h / 2 - 40, w, 30, FL_ALIGN_CENTER);

    drawButton("START GAME", w, h / 2 + 20);
}

void Menu::drawPauseMenu(int w, int h)
{
    drawOverlay(w, h);

    fl_color(FL_YELLOW);
    fl_font(FL_HELVETICA_BOLD, 32);
    fl_draw("PAUSED", 0, h / 2 - 80, w, 40, FL_ALIGN_CENTER);

    fl_color(FL_WHITE);
    fl_font(FL_HELVETICA, 16);
    fl_draw("Press ESC to resume", 0, h / 2 - 20, w, 30, FL_ALIGN_CENTER);

    drawButton("RESUME", w, h / 2 + 30);
}

void Menu::drawGameOver(int w, int h, int finalScore)
{
    drawOverlay(w, h);

    fl_color(FL_RED);
    fl_font(FL_HELVETICA_BOLD, 32);
    fl_draw("GAME OVER", 0, h / 2 - 100, w, 40, FL_ALIGN_CENTER);

    fl_color(FL_WHITE);
    fl_font(FL_HELVETICA_BOLD, 20);
    std::string scoreStr = "Final Score: " + std::to_string(finalScore);
    fl_draw(scoreStr.c_str(), 0, h / 2 - 40, w, 30, FL_ALIGN_CENTER);

    drawButton("RESTART (ENTER)", w, h / 2 + 20);
}

bool Menu::isButtonClicked(int mouseX, int mouseY) const
{
    return (
        mouseX >= btnX && mouseX <= btnX + btnW &&
        mouseY >= btnY && mouseY <= btnY + btnH
    );
}
